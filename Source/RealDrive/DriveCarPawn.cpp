#include "DriveCarPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"

ADriveCarPawn::ADriveCarPawn()
{
    PrimaryActorTick.bCanEverTick = true;
    Chassis = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Chassis"));
    SetRootComponent(Chassis);
    Chassis->SetCollisionProfileName(TEXT("BlockAll"));
    Chassis->SetSimulatePhysics(false);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CubeMesh.Succeeded())
    {
        Chassis->SetStaticMesh(CubeMesh.Object);
        Chassis->SetRelativeScale3D(FVector(2.15f, 0.92f, 0.42f));
        Chassis->SetRelativeLocation(FVector(0, 0, 72));
    }
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(Chassis);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(-40, 0, 145));
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 7.0f;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    FollowCamera->SetRelativeRotation(FRotator(-9, 0, 0));

    const FVector WheelPositions[] = {
        FVector(105, -88, 42), FVector(105, 88, 42),
        FVector(-108, -88, 42), FVector(-108, 88, 42)
    };
    for (int32 i = 0; i < 4; ++i)
    {
        UStaticMeshComponent* Wheel = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Wheel_%d"), i));
        Wheel->SetupAttachment(Chassis);
        if (CylinderMesh.Succeeded()) Wheel->SetStaticMesh(CylinderMesh.Object);
        Wheel->SetRelativeLocation(WheelPositions[i]);
        Wheel->SetRelativeRotation(FRotator(90, 0, 0));
        Wheel->SetRelativeScale3D(FVector(0.43f, 0.20f, 0.43f));
        Wheel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Wheels.Add(Wheel);
    }
}

void ADriveCarPawn::BeginPlay()
{
    Super::BeginPlay();
    AIWaypoints = {
        FVector(1800, 0, 10), FVector(1800, 650, 10),
        FVector(-1800, 650, 10), FVector(-1800, -650, 10),
        FVector(1800, -650, 10), FVector(1800, 0, 10)
    };
}

void ADriveCarPawn::SetAIDriver(bool bEnabled, int32 DriverIndex)
{
    bAIControlled = bEnabled;
    AIIndex = DriverIndex;
    WaypointIndex = (DriverIndex * 2) % FMath::Max(1, AIWaypoints.Num());
    if (bEnabled && FollowCamera) FollowCamera->SetActive(false);
}

void ADriveCarPawn::MoveForward(float Value) { if (!bAIControlled) ThrottleInput = FMath::Clamp(Value, -1.0f, 1.0f); }
void ADriveCarPawn::MoveRight(float Value) { if (!bAIControlled) SteeringInput = FMath::Clamp(Value, -1.0f, 1.0f); }
void ADriveCarPawn::Brake(float Value) { if (!bAIControlled) BrakeInput = FMath::Clamp(Value, 0.0f, 1.0f); }

void ADriveCarPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("Accelerate"), this, &ADriveCarPawn::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("Steer"), this, &ADriveCarPawn::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Brake"), this, &ADriveCarPawn::Brake);
}

void ADriveCarPawn::UpdateAI()
{
    if (AIWaypoints.Num() == 0) return;
    const FVector Target = AIWaypoints[WaypointIndex];
    const FVector ToTarget = Target - GetActorLocation();
    if (ToTarget.Size2D() < 260.0f) WaypointIndex = (WaypointIndex + 1) % AIWaypoints.Num();
    const FVector LocalTarget = GetActorTransform().InverseTransformPosition(Target);
    SteeringInput = FMath::Clamp(LocalTarget.Y / 900.0f, -1.0f, 1.0f);
    ThrottleInput = 0.72f;
    BrakeInput = FMath::Abs(SteeringInput) > 0.8f ? 0.18f : 0.0f;
}

void ADriveCarPawn::UpdateWheels(float DeltaSeconds)
{
    const float Spin = CurrentSpeed * DeltaSeconds / 38.0f;
    for (int32 i = 0; i < Wheels.Num(); ++i)
    {
        if (Wheels[i])
        {
            FRotator R = Wheels[i]->GetRelativeRotation();
            R.Roll += FMath::RadiansToDegrees(Spin);
            if (i < 2) R.Yaw = SteeringInput * 24.0f;
            Wheels[i]->SetRelativeRotation(R);
        }
    }
}

void ADriveCarPawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bAIControlled) UpdateAI();

    const float SafeDt = FMath::Min(DeltaSeconds, 0.05f);
    CurrentSpeed += ThrottleInput * Acceleration * SafeDt;
    if (BrakeInput > 0.01f)
        CurrentSpeed = FMath::FInterpConstantTo(CurrentSpeed, 0.0f, SafeDt, BrakeStrength * BrakeInput);
    else if (FMath::Abs(ThrottleInput) < 0.05f)
        CurrentSpeed = FMath::FInterpTo(CurrentSpeed, 0.0f, SafeDt, RollingResistance);
    CurrentSpeed = FMath::Clamp(CurrentSpeed, -MaxForwardSpeed * 0.32f, MaxForwardSpeed);

    const float SpeedFactor = FMath::Clamp(FMath::Abs(CurrentSpeed) / 900.0f, 0.12f, 1.0f);
    const float ReverseSign = CurrentSpeed >= 0.0f ? 1.0f : -1.0f;
    const float YawDelta = SteeringInput * SteeringRate * SpeedFactor * ReverseSign * SafeDt;

    // A small lateral component gives the car weight transfer and controllable slip
    // without the cost of a full Chaos vehicle setup in this lightweight prototype.
    LateralSpeed -= SteeringInput * FMath::Abs(CurrentSpeed)
        * FMath::DegreesToRadians(YawDelta) * 0.35f;
    LateralSpeed = FMath::FInterpTo(LateralSpeed, 0.0f, SafeDt, 2.4f);
    LateralSpeed = FMath::Clamp(LateralSpeed, -FMath::Abs(CurrentSpeed) * 0.28f,
        FMath::Abs(CurrentSpeed) * 0.28f);

    AddActorWorldRotation(FRotator(0, YawDelta, 0));
    const FVector Velocity = GetActorForwardVector() * CurrentSpeed
        + GetActorRightVector() * LateralSpeed;
    AddActorWorldOffset(Velocity * SafeDt, true);

    if (FollowCamera)
        FollowCamera->SetFieldOfView(80.0f + SpeedFactor * 8.0f);
    UpdateWheels(SafeDt);
}

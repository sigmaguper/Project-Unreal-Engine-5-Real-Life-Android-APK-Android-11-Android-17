#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "DriveCarPawn.generated.h"

class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class REALDRIVE_API ADriveCarPawn : public APawn
{
    GENERATED_BODY()

public:
    ADriveCarPawn();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void SetAIDriver(bool bEnabled, int32 DriverIndex = 0);
    float GetSpeedKmh() const { return FMath::Abs(CurrentSpeed) * 0.036f; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Chassis;
    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> Wheels;

    UPROPERTY(EditAnywhere, Category="Driving") float MaxForwardSpeed = 4200.0f;
    UPROPERTY(EditAnywhere, Category="Driving") float Acceleration = 2100.0f;
    UPROPERTY(EditAnywhere, Category="Driving") float BrakeStrength = 4300.0f;
    UPROPERTY(EditAnywhere, Category="Driving") float SteeringRate = 105.0f;
    UPROPERTY(EditAnywhere, Category="Driving") float RollingResistance = 0.72f;

    float ThrottleInput = 0.0f;
    float SteeringInput = 0.0f;
    float BrakeInput = 0.0f;
    float CurrentSpeed = 0.0f;
    float LateralSpeed = 0.0f;
    float CurrentSteerAngle = 0.0f;
    bool bAIControlled = false;
    int32 AIIndex = 0;
    int32 WaypointIndex = 0;
    TArray<FVector> AIWaypoints;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Brake(float Value);
    void UpdateAI();
    void UpdateWheels(float DeltaSeconds);
};

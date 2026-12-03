#include "DriveWorldBuilder.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"

ADriveWorldBuilder::ADriveWorldBuilder()
{
    PrimaryActorTick.bCanEverTick = false;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("/Engine/BasicShapes/Plane.Plane"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));

    auto AddBlock = [this](UStaticMesh* Mesh, const FVector& Location, const FVector& Scale)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("WorldPart_%s"), *Location.ToString()));
        Part->SetStaticMesh(Mesh);
        Part->SetupAttachment(GetRootComponent());
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionProfileName(TEXT("BlockAll"));
        return Part;
    };
    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    if (Plane.Succeeded())
    {
        AddBlock(Plane.Object, FVector(0, 0, -35), FVector(450, 450, 1));
        AddBlock(Plane.Object, FVector(0, 0, 8), FVector(40, 10, 1));
        AddBlock(Plane.Object, FVector(0, 0, 9), FVector(40, 0.12f, 1));
    }
    if (Cube.Succeeded())
    {
        for (int32 i = 0; i < 18; ++i)
        {
            const float X = -3600.0f + i * 420.0f;
            const float Height = 180.0f + (i % 4) * 90.0f;
            AddBlock(Cube.Object, FVector(X, 1250.0f, Height * 0.5f - 35), FVector(1.2f, 1.4f, Height / 100.0f));
            AddBlock(Cube.Object, FVector(X + 160.0f, -1350.0f, Height * 0.5f - 35), FVector(1.4f, 1.2f, Height / 100.0f));
        }
        for (int32 i = 0; i < 12; ++i)
        {
            const float X = -3000.0f + i * 540.0f;
            AddBlock(Cube.Object, FVector(X, 620.0f, 5), FVector(0.12f, 0.12f, 0.12f));
            AddBlock(Cube.Object, FVector(X, -620.0f, 5), FVector(0.12f, 0.12f, 0.12f));
        }
    }
}

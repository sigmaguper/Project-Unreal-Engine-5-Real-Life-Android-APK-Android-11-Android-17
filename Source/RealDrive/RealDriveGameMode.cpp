#include "RealDriveGameMode.h"
#include "DriveCarPawn.h"
#include "DriveWorldBuilder.h"
#include "DriveHUD.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/Controller.h"
#include "UObject/ConstructorHelpers.h"

ARealDriveGameMode::ARealDriveGameMode()
{
    DefaultPawnClass = ADriveCarPawn::StaticClass();
    HUDClass = ADriveHUD::StaticClass();
    PrimaryActorTick.bCanEverTick = false;
}

void ARealDriveGameMode::BeginPlay()
{
    Super::BeginPlay();
    UWorld* World = GetWorld();
    if (!World) return;

    World->SpawnActor<ADriveWorldBuilder>(ADriveWorldBuilder::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);

    const FVector BotStarts[] = {
        FVector(-700, 260, 100), FVector(-1250, -260, 100),
        FVector(-1850, 340, 100), FVector(-2450, -340, 100)
    };
    for (int32 i = 0; i < UE_ARRAY_COUNT(BotStarts); ++i)
    {
        ADriveCarPawn* Bot = World->SpawnActor<ADriveCarPawn>(ADriveCarPawn::StaticClass(), BotStarts[i], FRotator::ZeroRotator);
        if (Bot) Bot->SetAIDriver(true, i);
    }
}

AActor* ARealDriveGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    if (UWorld* World = GetWorld())
    {
        return World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(0, 0, 130), FRotator::ZeroRotator);
    }
    return Super::ChoosePlayerStart_Implementation(Player);
}

#include "DriveHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/Pawn.h"
#include "DriveCarPawn.h"

void ADriveHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;
    const float W = Canvas->SizeX;
    const float H = Canvas->SizeY;
    const FLinearColor White(0.92f, 0.95f, 1.0f, 0.95f);
    const FLinearColor Accent(0.25f, 0.78f, 0.95f, 0.95f);
    DrawRect(FLinearColor(0.015f, 0.025f, 0.04f, 0.55f), 24, 22, 300, 82);
    DrawText(TEXT("REALDRIVE  /  FREE ROAM"), White, 42, 34, nullptr, 1.15f);
    DrawText(TEXT("OFFLINE  •  AI TRAFFIC"), Accent, 42, 67, nullptr, 0.9f);
    DrawRect(FLinearColor(0.015f, 0.025f, 0.04f, 0.55f), W - 230, H - 92, 206, 66);
    APawn* P = PlayerOwner ? PlayerOwner->GetPawn() : nullptr;
    const ADriveCarPawn* Car = Cast<ADriveCarPawn>(P);
    const float Speed = Car ? Car->GetSpeedKmh() : 0.0f;
    DrawText(FString::Printf(TEXT("%03.0f  KM/H"), Speed), White, W - 210, H - 77, nullptr, 1.4f);
    DrawText(TEXT("WASD / ARROWS  •  SPACE BRAKE"), White, 28, H - 42, nullptr, 0.85f);
}

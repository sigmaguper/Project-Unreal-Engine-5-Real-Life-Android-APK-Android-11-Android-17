#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "DriveHUD.generated.h"

UCLASS()
class REALDRIVE_API ADriveHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};

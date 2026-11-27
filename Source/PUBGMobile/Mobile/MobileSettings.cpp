#include "MobileSettings.h"
#include "Kismet/GameplayStatics.h"

AMobileSettings::AMobileSettings()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AMobileSettings::BeginPlay()
{
    Super::BeginPlay();
    LoadSettings();
}

void AMobileSettings::LoadSettings()
{
    // Load from save game
    // UGameplayStatics::LoadGameFromSlot
}

void AMobileSettings::SaveSettings()
{
    // Save to save game
    // UGameplayStatics::SaveGameToSlot
}

void AMobileSettings::ApplyGraphicsQuality(int32 Quality)
{
    GraphicsQuality = Quality;
    switch (Quality)
    {
        case 0: // Low
            // Apply low quality settings
            break;
        case 1: // Medium
            // Apply medium quality settings
            break;
        case 2: // High
            // Apply high quality settings
            break;
        case 3: // Ultra
            // Apply ultra quality settings
            break;
    }
}

void AMobileSettings::ApplySensitivity(float Look, float Aim)
{
    LookSensitivity = Look;
    AimSensitivity = Aim;
}

void AMobileSettings::ApplyGyroscope(bool bEnable)
{
    bGyroscopeEnabled = bEnable;
}

void AMobileSettings::ApplyAutoFire(bool bEnable)
{
    bAutoFireEnabled = bEnable;
}

void AMobileSettings::ApplyAutoPickup(bool bEnable)
{
    bAutoPickupEnabled = bEnable;
}

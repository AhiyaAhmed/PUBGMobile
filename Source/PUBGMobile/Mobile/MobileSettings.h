#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MobileSettings.generated.h"

UCLASS()
class PUBGMOBILE_API AMobileSettings : public AActor
{
    GENERATED_BODY()
public:
    AMobileSettings();

    UFUNCTION(BlueprintCallable) void LoadSettings();
    UFUNCTION(BlueprintCallable) void SaveSettings();
    UFUNCTION(BlueprintCallable) void ApplyGraphicsQuality(int32 Quality);
    UFUNCTION(BlueprintCallable) void ApplySensitivity(float Look, float Aim);
    UFUNCTION(BlueprintCallable) void ApplyGyroscope(bool bEnable);
    UFUNCTION(BlueprintCallable) void ApplyAutoFire(bool bEnable);
    UFUNCTION(BlueprintCallable) void ApplyAutoPickup(bool bEnable);

    // Settings
    UPROPERTY(BlueprintReadWrite) int32 GraphicsQuality = 2; // 0=Low, 1=Med, 2=High, 3=Ultra
    UPROPERTY(BlueprintReadWrite) float LookSensitivity = 1.0f;
    UPROPERTY(BlueprintReadWrite) float AimSensitivity = 1.0f;
    UPROPERTY(BlueprintReadWrite) bool bGyroscopeEnabled = false;
    UPROPERTY(BlueprintReadWrite) bool bAutoFireEnabled = true;
    UPROPERTY(BlueprintReadWrite) bool bAutoPickupEnabled = true;
    UPROPERTY(BlueprintReadWrite) float MasterVolume = 1.0f;
    UPROPERTY(BlueprintReadWrite) float MusicVolume = 0.7f;
    UPROPERTY(BlueprintReadWrite) float SFXVolume = 1.0f;

protected:
    virtual void BeginPlay() override;

    void ApplyQualitySettings();
};

#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HUD_PUBG.generated.h"

class UProgressBar;
class UTextBlock;
class UImage;

UCLASS()
class PUBGMOBILE_API UHUD_PUBG : public UUserWidget
{
    GENERATED_BODY()
public:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    UFUNCTION(BlueprintCallable) void UpdateHealth(float Current, float Max);
    UFUNCTION(BlueprintCallable) void UpdateArmor(float Current, float Max);
    UFUNCTION(BlueprintCallable) void UpdateBoost(float Current, float Max);
    UFUNCTION(BlueprintCallable) void UpdateAmmo(int32 Current, int32 Reserve);
    UFUNCTION(BlueprintCallable) void UpdateWeaponName(FString Name);
    UFUNCTION(BlueprintCallable) void UpdateFireMode(FString Mode);
    UFUNCTION(BlueprintCallable) void UpdateKillFeed(FString Killer, FString Victim, FString Weapon);
    UFUNCTION(BlueprintCallable) void UpdateSafeZoneTimer(float Time);
    UFUNCTION(BlueprintCallable) void UpdateAliveCount(int32 Count);
    UFUNCTION(BlueprintCallable) void ShowHitMarker();
    UFUNCTION(BlueprintCallable) void ShowDamageIndicator(FVector Direction);

protected:
    // Bound widgets
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UProgressBar* HealthBar;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* HealthText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UProgressBar* ArmorBar;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* ArmorText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UProgressBar* BoostBar;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* AmmoText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* WeaponNameText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* FireModeText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* KillFeedText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* SafeZoneTimerText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* AliveCountText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UImage* HitMarker;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UImage* Crosshair;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UImage* MinimapImage;

    float HitMarkerTimer = 0.f;
};

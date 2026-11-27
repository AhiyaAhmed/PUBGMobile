#include "HUD_PUBG.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

void UHUD_PUBG::NativeConstruct()
{
    Super::NativeConstruct();
}

void UHUD_PUBG::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (HitMarkerTimer > 0.f)
    {
        HitMarkerTimer -= InDeltaTime;
        if (HitMarkerTimer <= 0.f && HitMarker)
        {
            HitMarker->SetVisibility(ESlateVisibility::Hidden);
        }
    }
}

void UHUD_PUBG::UpdateHealth(float Current, float Max)
{
    if (HealthBar) HealthBar->SetPercent(Current / Max);
    if (HealthText) HealthText->SetText(FText::AsNumber(FMath::RoundToInt(Current)));
}

void UHUD_PUBG::UpdateArmor(float Current, float Max)
{
    if (ArmorBar) ArmorBar->SetPercent(Max > 0 ? Current / Max : 0.f);
    if (ArmorText) ArmorText->SetText(FText::AsNumber(FMath::RoundToInt(Current)));
}

void UHUD_PUBG::UpdateBoost(float Current, float Max)
{
    if (BoostBar) BoostBar->SetPercent(Current / Max);
}

void UHUD_PUBG::UpdateAmmo(int32 Current, int32 Reserve)
{
    if (AmmoText)
    {
        AmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), Current, Reserve)));
    }
}

void UHUD_PUBG::UpdateWeaponName(FString Name)
{
    if (WeaponNameText) WeaponNameText->SetText(FText::FromString(Name));
}

void UHUD_PUBG::UpdateFireMode(FString Mode)
{
    if (FireModeText) FireModeText->SetText(FText::FromString(Mode));
}

void UHUD_PUBG::UpdateKillFeed(FString Killer, FString Victim, FString Weapon)
{
    if (KillFeedText)
    {
        KillFeedText->SetText(FText::FromString(FString::Printf(TEXT("%s killed %s with %s"), *Killer, *Victim, *Weapon)));
    }
}

void UHUD_PUBG::UpdateSafeZoneTimer(float Time)
{
    if (SafeZoneTimerText)
    {
        int32 Min = FMath::FloorToInt(Time / 60.f);
        int32 Sec = FMath::FloorToInt(FMath::Fmod(Time, 60.f));
        SafeZoneTimerText->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), Min, Sec)));
    }
}

void UHUD_PUBG::UpdateAliveCount(int32 Count)
{
    if (AliveCountText)
    {
        AliveCountText->SetText(FText::FromString(FString::Printf(TEXT("Alive: %d"), Count)));
    }
}

void UHUD_PUBG::ShowHitMarker()
{
    if (HitMarker)
    {
        HitMarker->SetVisibility(ESlateVisibility::Visible);
        HitMarkerTimer = 0.2f;
    }
}

void UHUD_PUBG::ShowDamageIndicator(FVector Direction)
{
    // Show damage direction indicator
}

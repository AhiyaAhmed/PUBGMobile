#include "WeaponSMG.h"

AWeaponSMG::AWeaponSMG()
{
    WeaponType = EWeaponType::SMG;
    Stats.Damage = 40.f;
    Stats.HeadshotMultiplier = 1.8f;
    Stats.FireRate = 0.065f;
    Stats.Range = 5000.f;
    Stats.BulletSpeed = 60000.f;
    Stats.MaxAmmo = 25;
    Stats.MaxReserve = 150;
    Stats.ReloadTime = 2.0f;
    Stats.ADSFOV = 75.f;
    Stats.HipFireSpread = 2.5f;
    Stats.ADSSpread = 0.8f;
    Stats.RecoilVertical = 0.8f;
    Stats.RecoilHorizontal = 0.6f;
}

void AWeaponSMG::BeginPlay()
{
    Super::BeginPlay();
}

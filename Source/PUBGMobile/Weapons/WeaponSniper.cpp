#include "WeaponSniper.h"

AWeaponSniper::AWeaponSniper()
{
    WeaponType = EWeaponType::SniperRifle;
    Stats.Damage = 105.f;
    Stats.HeadshotMultiplier = 3.0f;
    Stats.FireRate = 1.5f;
    Stats.Range = 20000.f;
    Stats.BulletSpeed = 100000.f;
    Stats.MaxAmmo = 5;
    Stats.MaxReserve = 20;
    Stats.ReloadTime = 3.5f;
    Stats.ADSFOV = 15.f;
    Stats.HipFireSpread = 8.f;
    Stats.ADSSpread = 0.1f;
    Stats.RecoilVertical = 5.f;
    Stats.RecoilHorizontal = 2.f;
}

void AWeaponSniper::BeginPlay()
{
    Super::BeginPlay();
}

void AWeaponSniper::FireShot()
{
    // Bolt action: single shot only
    Super::FireShot();
    StopFire(); // No auto-fire
}

#include "WeaponShotgun.h"
#include "Kismet/GameplayStatics.h"

AWeaponShotgun::AWeaponShotgun()
{
    WeaponType = EWeaponType::Shotgun;
    Stats.Damage = 22.f; // per pellet
    Stats.HeadshotMultiplier = 1.5f;
    Stats.FireRate = 0.8f;
    Stats.Range = 1000.f;
    Stats.BulletSpeed = 40000.f;
    Stats.MaxAmmo = 5;
    Stats.MaxReserve = 25;
    Stats.ReloadTime = 3.0f;
    Stats.ADSFOV = 80.f;
    Stats.HipFireSpread = 6.f;
    Stats.ADSSpread = 3.f;
    Stats.RecoilVertical = 3.f;
    Stats.RecoilHorizontal = 1.5f;
}

void AWeaponShotgun::BeginPlay()
{
    Super::BeginPlay();
}

void AWeaponShotgun::FireShot()
{
    if (CurrentAmmo <= 0) { StopFire(); return; }
    CurrentAmmo--;

    if (MuzzleFlash) UGameplayStatics::SpawnEmitterAttached(MuzzleFlash, Mesh, "Muzzle");
    if (FireSound) UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());

    // Fire multiple pellets
    for (int32 i = 0; i < PelletCount; i++)
    {
        // Each pellet is a line trace with random spread
        // (simplified - actual implementation would trace each pellet)
    }

    ApplyRecoil();
}

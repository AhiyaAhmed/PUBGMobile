#include "Weapon.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h"
#include "DrawDebugHelpers.h"

AWeapon::AWeapon()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;
    MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
    MuzzlePoint->SetupAttachment(Mesh, "Muzzle");
}

void AWeapon::BeginPlay()
{
    Super::BeginPlay();
    CurrentAmmo = Stats.MaxAmmo;
    ReserveAmmo = Stats.MaxReserve;
}

void AWeapon::StartFire()
{
    if (bFiring || CurrentAmmo <= 0) return;
    bFiring = true;

    switch (CurrentFireMode)
    {
        case EFireMode::Single: FireSingle(); break;
        case EFireMode::Burst: FireBurst(); break;
        case EFireMode::Auto: FireAuto(); break;
    }
}

void AWeapon::StopFire()
{
    bFiring = false;
    GetWorldTimerManager().ClearTimer(FireTimer);
}

void AWeapon::FireSingle()
{
    FireShot();
    // No timer for single
}

void AWeapon::FireBurst()
{
    int32 BurstCount = 0;
    GetWorldTimerManager().SetTimer(FireTimer, [this, BurstCount]() mutable
    {
        if (BurstCount < 3 && CurrentAmmo > 0)
        {
            FireShot();
            BurstCount++;
        }
        else
        {
            StopFire();
        }
    }, Stats.FireRate, true);
}

void AWeapon::FireAuto()
{
    FireShot();
    GetWorldTimerManager().SetTimer(FireTimer, this, &AWeapon::FireShot, Stats.FireRate, true);
}

void AWeapon::FireShot()
{
    if (CurrentAmmo <= 0) { StopFire(); return; }
    CurrentAmmo--;

    // Muzzle flash
    if (MuzzleFlash) UGameplayStatics::SpawnEmitterAttached(MuzzleFlash, Mesh, "Muzzle");

    // Fire sound
    if (FireSound) UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());

    // Spawn bullet trace (hitscan with bullet drop)
    SpawnBulletTrace();

    // Shell eject
    SpawnShellEject();

    // Recoil
    ApplyRecoil();

    // Play fire montage
    if (ACharacter* OwnerChar = Cast<ACharacter>(GetOwner()))
    {
        if (UAnimInstance* Anim = OwnerChar->GetMesh()->GetAnimInstance())
        {
            if (FireMontage) Anim->Montage_Play(FireMontage, 1.f);
        }
    }
}

void AWeapon::SpawnBulletTrace()
{
    ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
    if (!OwnerChar) return;

    // Get camera location and direction
    FVector Start = OwnerChar->GetFollowCamera()->GetComponentLocation();
    FVector Dir = OwnerChar->GetFollowCamera()->GetForwardVector();

    // Apply spread
    float Spread = Stats.HipFireSpread;
    // ADS reduces spread
    // (check if aiming)

    FVector End = Start + Dir * Stats.Range;

    // Line trace with bullet drop (simplified)
    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);
    Params.AddIgnoredActor(GetOwner());

    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        // Apply damage
        if (AActor* HitActor = Hit.GetActor())
        {
            if (UHealthComponent* Health = HitActor->FindComponentByClass<UHealthComponent>())
            {
                bool bHeadshot = Hit.BoneName.ToString().Contains("head");
                Health->ApplyDamage(Stats.Damage, GetOwner(), bHeadshot);
            }
        }

        // Impact effect
        if (ImpactEffect) UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactEffect, Hit.ImpactPoint, Hit.ImpactNormal.Rotation());
    }
}

void AWeapon::SpawnShellEject()
{
    // Spawn shell casing particle
    // (Niagara system)
}

void AWeapon::ApplyRecoil()
{
    if (AController* PC = Cast<ACharacter>(GetOwner())->GetController())
    {
        float Vert = Stats.RecoilVertical * GripRecoilMultiplier * StockRecoilMultiplier;
        float Horiz = Stats.RecoilHorizontal * GripRecoilMultiplier * StockRecoilMultiplier;
        PC->AddPitchInput(-Vert);
        PC->AddYawInput(FMath::RandRange(-Horiz, Horiz));
    }
}

void AWeapon::Reload()
{
    if (bFiring || CurrentAmmo == Stats.MaxAmmo) return;
    StopFire();

    int32 Need = Stats.MaxAmmo - CurrentAmmo;
    int32 Available = ReserveAmmo;
    int32 Take = FMath::Min(Need, Available);

    // Play reload montage
    if (ACharacter* OwnerChar = Cast<ACharacter>(GetOwner()))
    {
        if (UAnimInstance* Anim = OwnerChar->GetMesh()->GetAnimInstance())
        {
            if (ReloadMontage) Anim->Montage_Play(ReloadMontage, 1.f);
        }
    }

    // Delay reload (animation-based)
    GetWorldTimerManager().SetTimer(ReloadTimer, [this, Take]()
    {
        CurrentAmmo += Take;
        ReserveAmmo -= Take;
        if (ReloadSound) UGameplayStatics::PlaySoundAtLocation(this, ReloadSound, GetActorLocation());
    }, Stats.ReloadTime, false);
}

void AWeapon::SwitchFireMode()
{
    switch (CurrentFireMode)
    {
        case EFireMode::Auto: CurrentFireMode = EFireMode::Single; break;
        case EFireMode::Single: CurrentFireMode = EFireMode::Burst; break;
        case EFireMode::Burst: CurrentFireMode = EFireMode::Auto; break;
    }
}

void AWeapon::AttachScope(FName ScopeId)
{
    // Spawn scope mesh on Scope socket
    // Update ADS FOV
    if (ScopeId == "Scope_2x") ScopeZoomMultiplier = 2.f;
    else if (ScopeId == "Scope_4x") ScopeZoomMultiplier = 4.f;
    else if (ScopeId == "Scope_8x") ScopeZoomMultiplier = 8.f;
    else if (ScopeId == "Scope_15x") ScopeZoomMultiplier = 15.f;
}

void AWeapon::AttachMuzzle(FName MuzzleId)
{
    // Spawn muzzle attachment
    // Update muzzle flash
}

void AWeapon::AttachGrip(FName GripId)
{
    // Spawn grip mesh
    // Update recoil multipliers
    if (GripId == "Grip_Vertical") GripRecoilMultiplier = 0.7f;
    else if (GripId == "Grip_Angled") GripRecoilMultiplier = 0.8f;
    else if (GripId == "Grip_Thumb") GripRecoilMultiplier = 0.85f;
}

void AWeapon::AttachMagazine(FName MagId)
{
    // Update ammo capacity
    if (MagId == "Mag_Extended") MagCapacityMultiplier = 1.5f;
    else if (MagId == "Mag_QuickDraw") { /* faster reload */ }
    Stats.MaxAmmo = FMath::RoundToInt(Stats.MaxAmmo * MagCapacityMultiplier);
}

void AWeapon::AttachStock(FName StockId)
{
    // Update recoil
    if (StockId == "Stock_Tactical") StockRecoilMultiplier = 0.8f;
    else if (StockId == "Stock_CheekPad") StockRecoilMultiplier = 0.9f;
}

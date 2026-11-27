#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

class USkeletalMeshComponent;
class UParticleSystem;
class USoundBase;
class UAnimMontage;

UENUM(BlueprintType)
enum class EWeaponType : uint8 { AssaultRifle, SMG, SniperRifle, DMR, Shotgun, Pistol, Melee, Throwable };

UENUM(BlueprintType)
enum class EFireMode : uint8 { Single, Burst, Auto };

USTRUCT(BlueprintType)
struct FWeaponStats
{
    GENERATED_BODY()
    UPROPERTY(EditDefaultsOnly) float Damage = 40.f;
    UPROPERTY(EditDefaultsOnly) float HeadshotMultiplier = 2.5f;
    UPROPERTY(EditDefaultsOnly) float FireRate = 0.1f;
    UPROPERTY(EditDefaultsOnly) float Range = 10000.f;
    UPROPERTY(EditDefaultsOnly) float BulletSpeed = 80000.f;
    UPROPERTY(EditDefaultsOnly) int32 MaxAmmo = 30;
    UPROPERTY(EditDefaultsOnly) int32 MaxReserve = 180;
    UPROPERTY(EditDefaultsOnly) float ReloadTime = 2.5f;
    UPROPERTY(EditDefaultsOnly) float ADSFOV = 70.f;
    UPROPERTY(EditDefaultsOnly) float HipFireSpread = 3.f;
    UPROPERTY(EditDefaultsOnly) float ADSSpread = 0.5f;
    UPROPERTY(EditDefaultsOnly) float RecoilVertical = 1.f;
    UPROPERTY(EditDefaultsOnly) float RecoilHorizontal = 0.5f;
};

UCLASS()
class PUBGMOBILE_API AWeapon : public AActor
{
    GENERATED_BODY()
public:
    AWeapon();

    // Fire
    UFUNCTION(BlueprintCallable) void StartFire();
    UFUNCTION(BlueprintCallable) void StopFire();
    UFUNCTION(BlueprintCallable) void FireShot();
    UFUNCTION(BlueprintCallable) void Reload();
    UFUNCTION(BlueprintCallable) void SwitchFireMode();

    // Attachments
    UFUNCTION(BlueprintCallable) void AttachScope(FName ScopeId);
    UFUNCTION(BlueprintCallable) void AttachMuzzle(FName MuzzleId);
    UFUNCTION(BlueprintCallable) void AttachGrip(FName GripId);
    UFUNCTION(BlueprintCallable) void AttachMagazine(FName MagId);
    UFUNCTION(BlueprintCallable) void AttachStock(FName StockId);

    // Getters
    UFUNCTION(BlueprintPure) int32 GetCurrentAmmo() const { return CurrentAmmo; }
    UFUNCTION(BlueprintPure) int32 GetReserveAmmo() const { return ReserveAmmo; }
    UFUNCTION(BlueprintPure) EWeaponType GetWeaponType() const { return WeaponType; }
    UFUNCTION(BlueprintPure) EFireMode GetFireMode() const { return CurrentFireMode; }
    UFUNCTION(BlueprintPure) FWeaponStats GetStats() const { return Stats; }

    UPROPERTY(EditDefaultsOnly, Category="Weapon") EWeaponType WeaponType = EWeaponType::AssaultRifle;
    UPROPERTY(EditDefaultsOnly, Category="Weapon") FWeaponStats Stats;
    UPROPERTY(EditDefaultsOnly, Category="Weapon") USkeletalMesh* WeaponMesh;
    UPROPERTY(EditDefaultsOnly, Category="FX") UParticleSystem* MuzzleFlash;
    UPROPERTY(EditDefaultsOnly, Category="FX") UParticleSystem* ImpactEffect;
    UPROPERTY(EditDefaultsOnly, Category="FX") USoundBase* FireSound;
    UPROPERTY(EditDefaultsOnly, Category="FX") USoundBase* ReloadSound;
    UPROPERTY(EditDefaultsOnly, Category="Animation") UAnimMontage* FireMontage;
    UPROPERTY(EditDefaultsOnly, Category="Animation") UAnimMontage* ReloadMontage;

    // Attachments
    UPROPERTY(EditDefaultsOnly, Category="Attachments") FName ScopeSocket = "Scope";
    UPROPERTY(EditDefaultsOnly, Category="Attachments") FName MuzzleSocket = "Muzzle";
    UPROPERTY(EditDefaultsOnly, Category="Attachments") FName GripSocket = "Grip";
    UPROPERTY(EditDefaultsOnly, Category="Attachments") FName MagSocket = "Mag";
    UPROPERTY(EditDefaultsOnly, Category="Attachments") FName StockSocket = "Stock";

protected:
    virtual void BeginPlay() override;
    void FireSingle();
    void FireBurst();
    void FireAuto();
    void ApplyRecoil();
    void SpawnBulletTrace();
    void SpawnShellEject();

    UPROPERTY(VisibleAnywhere) USkeletalMeshComponent* Mesh;
    UPROPERTY(VisibleAnywhere) USceneComponent* MuzzlePoint;

    int32 CurrentAmmo = 0;
    int32 ReserveAmmo = 0;
    bool bFiring = false;
    EFireMode CurrentFireMode = EFireMode::Auto;
    FTimerHandle FireTimer;
    FTimerHandle ReloadTimer;

    // Recoil
    float CurrentRecoilVertical = 0.f;
    float CurrentRecoilHorizontal = 0.f;

    // Attachments (multipliers)
    float ScopeZoomMultiplier = 1.f;
    float MuzzleFlashMultiplier = 1.f;
    float GripRecoilMultiplier = 1.f;
    float MagCapacityMultiplier = 1.f;
    float StockRecoilMultiplier = 1.f;
};

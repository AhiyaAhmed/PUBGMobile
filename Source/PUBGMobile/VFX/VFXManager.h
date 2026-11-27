#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VFXManager.generated.h"

UCLASS()
class PUBGMOBILE_API AVFXManager : public AActor
{
    GENERATED_BODY()
public:
    AVFXManager();

    UFUNCTION(BlueprintCallable) void SpawnMuzzleFlash(FVector Location, FRotator Rotation);
    UFUNCTION(BlueprintCallable) void SpawnBloodSplatter(FVector Location, FRotator Rotation);
    UFUNCTION(BlueprintCallable) void SpawnExplosion(FVector Location);
    UFUNCTION(BlueprintCallable) void SpawnSmokeGrenade(FVector Location);
    UFUNCTION(BlueprintCallable) void SpawnBulletTracer(FVector Start, FVector End);
    UFUNCTION(BlueprintCallable) void SpawnShellEject(FVector Location, FRotator Rotation);

    UPROPERTY(EditDefaultsOnly) class UNiagaraSystem* MuzzleFlashFX;
    UPROPERTY(EditDefaultsOnly) class UNiagaraSystem* BloodSplatterFX;
    UPROPERTY(EditDefaultsOnly) class UNiagaraSystem* ExplosionFX;
    UPROPERTY(EditDefaultsOnly) class UNiagaraSystem* SmokeGrenadeFX;
    UPROPERTY(EditDefaultsOnly) class UNiagaraSystem* BulletTracerFX;
    UPROPERTY(EditDefaultsOnly) class UNiagaraSystem* ShellEjectFX;

protected:
    virtual void BeginPlay() override;
};

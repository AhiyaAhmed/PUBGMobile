#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AudioManager.generated.h"

UCLASS()
class PUBGMOBILE_API AAudioManager : public AActor
{
    GENERATED_BODY()
public:
    AAudioManager();

    UFUNCTION(BlueprintCallable) void PlayFootstep(FVector Location, float Volume = 1.f);
    UFUNCTION(BlueprintCallable) void PlayGunshot(FVector Location, USoundBase* Sound, float Volume = 1.f);
    UFUNCTION(BlueprintCallable) void PlayReload(USoundBase* Sound);
    UFUNCTION(BlueprintCallable) void PlayHitSound(FVector Location);
    UFUNCTION(BlueprintCallable) void PlayDeathSound(FVector Location);
    UFUNCTION(BlueprintCallable) void PlayGrenadeExplosion(FVector Location);
    UFUNCTION(BlueprintCallable) void PlayVehicleSound(FVector Location, USoundBase* Sound);
    UFUNCTION(BlueprintCallable) void PlayUI Sound(USoundBase* Sound);
    UFUNCTION(BlueprintCallable) void PlayMusic(USoundBase* Music, bool bLoop = true);
    UFUNCTION(BlueprintCallable) void StopMusic();

    UPROPERTY(EditDefaultsOnly) USoundBase* FootstepSound;
    UPROPERTY(EditDefaultsOnly) USoundBase* GunshotSound;
    UPROPERTY(EditDefaultsOnly) USoundBase* ReloadSound;
    UPROPERTY(EditDefaultsOnly) USoundBase* HitSound;
    UPROPERTY(EditDefaultsOnly) USoundBase* DeathSound;
    UPROPERTY(EditDefaultsOnly) USoundBase* ExplosionSound;
    UPROPERTY(EditDefaultsOnly) USoundBase* UIClickSound;
    UPROPERTY(EditDefaultsOnly) USoundBase* BackgroundMusic;

protected:
    virtual void BeginPlay() override;

    UPROPERTY() UAudioComponent* MusicComponent;
};

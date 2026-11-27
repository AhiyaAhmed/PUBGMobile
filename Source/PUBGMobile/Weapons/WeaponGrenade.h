#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponGrenade.generated.h"

UCLASS()
class PUBGMOBILE_API AWeaponGrenade : public AActor
{
    GENERATED_BODY()
public:
    AWeaponGrenade();
    UFUNCTION(BlueprintCallable) void Throw(FVector Direction, float Force);
protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(EditDefaultsOnly) float ExplosionRadius = 500.f;
    UPROPERTY(EditDefaultsOnly) float ExplosionDamage = 100.f;
    UPROPERTY(EditDefaultsOnly) float FuseTime = 3.f;
    UPROPERTY(EditDefaultsOnly) UStaticMeshComponent* Mesh;

    float Timer = 0.f;
    bool bThrown = false;
    void Explode();
};

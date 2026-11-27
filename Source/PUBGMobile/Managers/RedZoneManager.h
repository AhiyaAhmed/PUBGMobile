#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RedZoneManager.generated.h"

UCLASS()
class PUBGMOBILE_API ARedZoneManager : public AActor
{
    GENERATED_BODY()
public:
    ARedZoneManager();

    UFUNCTION(BlueprintCallable) void StartRedZone();
    UFUNCTION(BlueprintCallable) void StopRedZone();

    UPROPERTY(EditDefaultsOnly) float ZoneRadius = 1000.f;
    UPROPERTY(EditDefaultsOnly) float DamagePerSecond = 5.f;
    UPROPERTY(EditDefaultsOnly) float Duration = 60.f;
    UPROPERTY(EditDefaultsOnly) int32 BombCount = 20;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    void UpdateZone(float DeltaTime);
    void SpawnBombs();
    void ApplyDamage();

    bool bActive = false;
    float Timer = 0.f;
    FVector ZoneCenter = FVector::ZeroVector;
    float BombTimer = 0.f;
};

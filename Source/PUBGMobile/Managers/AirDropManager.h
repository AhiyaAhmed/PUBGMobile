#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AirDropManager.generated.h"

UCLASS()
class PUBGMOBILE_API AAirDropManager : public AActor
{
    GENERATED_BODY()
public:
    AAirDropManager();

    UFUNCTION(BlueprintCallable) void SpawnAirDrop();
    UFUNCTION(BlueprintCallable) void SpawnAirDropAt(FVector Location);

    UPROPERTY(EditDefaultsOnly) float SpawnInterval = 300.f; // 5 min
    UPROPERTY(EditDefaultsOnly) int32 MaxAirDrops = 3;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    void UpdateTimer(float DeltaTime);
    FVector GetRandomDropLocation();

    float Timer = 0.f;
    int32 CurrentAirDrops = 0;
};

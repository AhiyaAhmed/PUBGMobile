#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VehicleManager.generated.h"

class AVehicleBase;

USTRUCT(BlueprintType)
struct FVehicleSpawnPoint
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) FVector Location;
    UPROPERTY(EditAnywhere) FRotator Rotation;
    UPROPERTY(EditAnywhere) TSubclassOf<AVehicleBase> VehicleClass;
};

UCLASS()
class PUBGMOBILE_API AVehicleManager : public AActor
{
    GENERATED_BODY()
public:
    AVehicleManager();

    UFUNCTION(BlueprintCallable) void SpawnVehicles();
    UFUNCTION(BlueprintCallable) void SpawnVehicleAt(FVector Location, FRotator Rotation, TSubclassOf<AVehicleBase> VehicleClass);
    UFUNCTION(BlueprintCallable) void DespawnAllVehicles();

    UPROPERTY(EditAnywhere, Category="Vehicles") TArray<FVehicleSpawnPoint> SpawnPoints;
    UPROPERTY(EditAnywhere, Category="Vehicles") int32 MaxVehicles = 20;

protected:
    virtual void BeginPlay() override;

    UPROPERTY() TArray<AVehicleBase*> SpawnedVehicles;
};

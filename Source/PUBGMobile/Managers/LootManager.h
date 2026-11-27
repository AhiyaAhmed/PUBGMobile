#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LootManager.generated.h"

USTRUCT(BlueprintType)
struct FLootTableEntry
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) FName ItemId;
    UPROPERTY(EditAnywhere) float SpawnChance = 0.5f;
    UPROPERTY(EditAnywhere) int32 MinQuantity = 1;
    UPROPERTY(EditAnywhere) int32 MaxQuantity = 1;
    UPROPERTY(EditAnywhere) float Weight = 1.f;
};

USTRUCT(BlueprintType)
struct FLootSpawnPoint
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) FVector Location;
    UPROPERTY(EditAnywhere) float SpawnRadius = 500.f;
    UPROPERTY(EditAnywhere) int32 MaxItems = 5;
};

UCLASS()
class PUBGMOBILE_API ALootManager : public AActor
{
    GENERATED_BODY()
public:
    ALootManager();

    UFUNCTION(BlueprintCallable) void SpawnLoot();
    UFUNCTION(BlueprintCallable) void SpawnLootAtLocation(FVector Location, int32 Count);
    UFUNCTION(BlueprintCallable) void SpawnAirDrop(FVector Location);

    UPROPERTY(EditAnywhere, Category="Loot") TArray<FLootTableEntry> LootTable;
    UPROPERTY(EditAnywhere, Category="Loot") TArray<FLootSpawnPoint> SpawnPoints;
    UPROPERTY(EditAnywhere, Category="Loot") int32 TotalItemsToSpawn = 1000;

protected:
    virtual void BeginPlay() override;

    FName GetRandomLootItem();
    void SpawnLootItem(FName ItemId, FVector Location, int32 Quantity);
};

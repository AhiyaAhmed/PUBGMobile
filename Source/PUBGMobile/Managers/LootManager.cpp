#include "LootManager.h"
#include "Engine/World.h"

ALootManager::ALootManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ALootManager::BeginPlay()
{
    Super::BeginPlay();
    SpawnLoot();
}

void ALootManager::SpawnLoot()
{
    for (const FLootSpawnPoint& Point : SpawnPoints)
    {
        SpawnLootAtLocation(Point.Location, Point.MaxItems);
    }
}

void ALootManager::SpawnLootAtLocation(FVector Location, int32 Count)
{
    for (int32 i = 0; i < Count; i++)
    {
        FName ItemId = GetRandomLootItem();
        if (!ItemId.IsNone())
        {
            FVector Offset = FMath::VRand() * FMath::RandRange(0.f, 300.f);
            Offset.Z = 0.f;
            SpawnLootItem(ItemId, Location + Offset, 1);
        }
    }
}

void ALootManager::SpawnAirDrop(FVector Location)
{
    // Spawn air drop crate
    // Contains high-tier loot
    TArray<FName> AirDropItems = {
        "Weapon_AWM", "Weapon_M24", "Weapon_Mk14",
        "Armor_Level3", "Helmet_Level3",
        "Scope_8x", "Scope_15x",
        "MedKit", "Adrenaline"
    };

    for (int32 i = 0; i < 5; i++)
    {
        int32 Idx = FMath::RandRange(0, AirDropItems.Num() - 1);
        SpawnLootItem(AirDropItems[Idx], Location, 1);
    }
}

FName ALootManager::GetRandomLootItem()
{
    // Weighted random selection
    float TotalWeight = 0.f;
    for (const FLootTableEntry& Entry : LootTable)
        TotalWeight += Entry.Weight * Entry.SpawnChance;

    float Rand = FMath::FRand() * TotalWeight;
    float Accum = 0.f;
    for (const FLootTableEntry& Entry : LootTable)
    {
        Accum += Entry.Weight * Entry.SpawnChance;
        if (Rand <= Accum)
            return Entry.ItemId;
    }
    return NAME_None;
}

void ALootManager::SpawnLootItem(FName ItemId, FVector Location, int32 Quantity)
{
    // Spawn loot actor at location
    // (Blueprint handles actual mesh spawn)
}

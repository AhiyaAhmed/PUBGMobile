#include "VehicleManager.h"
#include "VehicleBase.h"
#include "Kismet/GameplayStatics.h"

AVehicleManager::AVehicleManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AVehicleManager::BeginPlay()
{
    Super::BeginPlay();
    SpawnVehicles();
}

void AVehicleManager::SpawnVehicles()
{
    int32 Spawned = 0;
    for (const FVehicleSpawnPoint& Point : SpawnPoints)
    {
        if (Spawned >= MaxVehicles) break;
        if (Point.VehicleClass)
        {
            SpawnVehicleAt(Point.Location, Point.Rotation, Point.VehicleClass);
            Spawned++;
        }
    }
}

void AVehicleManager::SpawnVehicleAt(FVector Location, FRotator Rotation, TSubclassOf<AVehicleBase> VehicleClass)
{
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AVehicleBase* Vehicle = GetWorld()->SpawnActor<AVehicleBase>(VehicleClass, Location, Rotation, Params);
    if (Vehicle)
    {
        SpawnedVehicles.Add(Vehicle);
    }
}

void AVehicleManager::DespawnAllVehicles()
{
    for (AVehicleBase* Vehicle : SpawnedVehicles)
    {
        if (Vehicle) Vehicle->Destroy();
    }
    SpawnedVehicles.Empty();
}

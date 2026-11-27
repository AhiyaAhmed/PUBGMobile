#include "AirDropManager.h"
#include "Kismet/GameplayStatics.h"

AAirDropManager::AAirDropManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AAirDropManager::BeginPlay()
{
    Super::BeginPlay();
    Timer = SpawnInterval;
}

void AAirDropManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    UpdateTimer(DeltaTime);
}

void AAirDropManager::UpdateTimer(float DeltaTime)
{
    Timer -= DeltaTime;
    if (Timer <= 0.f && CurrentAirDrops < MaxAirDrops)
    {
        Timer = SpawnInterval;
        SpawnAirDrop();
    }
}

void AAirDropManager::SpawnAirDrop()
{
    FVector Location = GetRandomDropLocation();
    SpawnAirDropAt(Location);
}

void AAirDropManager::SpawnAirDropAt(FVector Location)
{
    // Spawn air drop crate at location
    // (Blueprint handles actual mesh spawn)
    CurrentAirDrops++;
}

FVector AAirDropManager::GetRandomDropLocation()
{
    // Random location within safe zone
    return FVector::ZeroVector; // Placeholder
}

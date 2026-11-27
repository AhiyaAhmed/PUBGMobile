#include "RedZoneManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ARedZoneManager::ARedZoneManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ARedZoneManager::BeginPlay()
{
    Super::BeginPlay();
}

void ARedZoneManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bActive)
    {
        UpdateZone(DeltaTime);
    }
}

void ARedZoneManager::StartRedZone()
{
    bActive = true;
    Timer = Duration;
    ZoneCenter = FVector::ZeroVector; // Random location
    SpawnBombs();
}

void ARedZoneManager::StopRedZone()
{
    bActive = false;
}

void ARedZoneManager::UpdateZone(float DeltaTime)
{
    Timer -= DeltaTime;
    if (Timer <= 0.f)
    {
        StopRedZone();
        return;
    }

    BombTimer -= DeltaTime;
    if (BombTimer <= 0.f)
    {
        BombTimer = 2.f;
        SpawnBombs();
    }

    ApplyDamage();
}

void ARedZoneManager::SpawnBombs()
{
    // Spawn bomb projectiles in zone
}

void ARedZoneManager::ApplyDamage()
{
    TArray<AActor*> Players;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APUBGCharacter::StaticClass(), Players);

    for (AActor* Player : Players)
    {
        float Dist = FVector::Dist(Player->GetActorLocation(), ZoneCenter);
        if (Dist <= ZoneRadius)
        {
            if (UHealthComponent* Health = Player->FindComponentByClass<UHealthComponent>())
            {
                Health->ApplyDamage(DamagePerSecond * GetWorld()->GetDeltaSeconds(), this, false);
            }
        }
    }
}

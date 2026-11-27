#include "SafeZoneManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Components/SphereComponent.h"

ASafeZoneManager::ASafeZoneManager()
{
    PrimaryActorTick.bCanEverTick = true;

    // Default phases (PUBG-স্টাইল)
    Phases.Add({180.f, 120.f, 0.5f, 4000.f});   // Phase 1
    Phases.Add({120.f, 90.f, 1.f, 2800.f});      // Phase 2
    Phases.Add({90.f, 60.f, 2.f, 1800.f});       // Phase 3
    Phases.Add({60.f, 45.f, 5.f, 1000.f});       // Phase 4
    Phases.Add({45.f, 30.f, 8.f, 500.f});        // Phase 5
    Phases.Add({30.f, 20.f, 10.f, 250.f});       // Phase 6
    Phases.Add({20.f, 15.f, 12.f, 100.f});       // Phase 7
    Phases.Add({15.f, 10.f, 15.f, 50.f});        // Phase 8
}

void ASafeZoneManager::BeginPlay()
{
    Super::BeginPlay();
    if (Phases.Num() > 0)
    {
        CurrentZoneRadius = Phases[0].SafeRadius;
        NextZoneRadius = Phases.Num() > 1 ? Phases[1].SafeRadius : Phases[0].SafeRadius * 0.7f;
        CurrentZoneCenter = FVector::ZeroVector;
        NextZoneCenter = GenerateRandomCenter(CurrentZoneCenter, CurrentZoneRadius * 0.3f);
    }
}

void ASafeZoneManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    UpdateZone(DeltaTime);
    ApplyZoneDamage();
}

void ASafeZoneManager::StartZoneSequence()
{
    CurrentPhase = 0;
    PhaseTimer = Phases[0].WaitTime;
    bIsShrinking = false;
}

void ASafeZoneManager::UpdateZone(float DeltaTime)
{
    if (CurrentPhase >= Phases.Num()) return;

    FZonePhase& Phase = Phases[CurrentPhase];

    if (!bIsShrinking)
    {
        // Wait phase
        PhaseTimer -= DeltaTime;
        if (PhaseTimer <= 0.f)
        {
            bIsShrinking = true;
            PhaseTimer = Phase.ShrinkTime;
            CurrentDamage = Phase.DamagePerSecond;
            OnZonePhaseChanged.Broadcast(CurrentPhase);
        }
    }
    else
    {
        // Shrink phase
        ShrinkZone(DeltaTime);
        PhaseTimer -= DeltaTime;
        if (PhaseTimer <= 0.f)
        {
            bIsShrinking = false;
            CurrentPhase++;
            if (CurrentPhase < Phases.Num())
            {
                PhaseTimer = Phases[CurrentPhase].WaitTime;
                NextZoneRadius = Phases[CurrentPhase].SafeRadius;
                NextZoneCenter = GenerateRandomCenter(CurrentZoneCenter, CurrentZoneRadius * 0.3f);
            }
        }
    }
}

void ASafeZoneManager::ShrinkZone(float DeltaTime)
{
    FZonePhase& Phase = Phases[CurrentPhase];
    float TotalShrinkTime = Phase.ShrinkTime;
    float Progress = 1.f - (PhaseTimer / TotalShrinkTime);
    Progress = FMath::Clamp(Progress, 0.f, 1.f);

    // Interpolate center and radius
    CurrentZoneCenter = FMath::Lerp(CurrentZoneCenter, NextZoneCenter, Progress * 0.01f);
    CurrentZoneRadius = FMath::Lerp(CurrentZoneRadius, NextZoneRadius, Progress * 0.01f);

    OnZoneShrinking.Broadcast(CurrentZoneCenter, CurrentZoneRadius);
}

void ASafeZoneManager::ApplyZoneDamage()
{
    if (!bIsShrinking) return;

    // Find all players outside zone
    TArray<AActor*> Players;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APUBGCharacter::StaticClass(), Players);

    for (AActor* Player : Players)
    {
        if (FVector::Dist(Player->GetActorLocation(), CurrentZoneCenter) > CurrentZoneRadius)
        {
            if (UHealthComponent* Health = Player->FindComponentByClass<UHealthComponent>())
            {
                Health->ApplyDamage(CurrentDamage * GetWorld()->GetDeltaSeconds(), this, false);
            }
        }
    }
}

FVector ASafeZoneManager::GenerateRandomCenter(FVector CurrentCenter, float MaxOffset)
{
    FVector Offset = FMath::VRand() * FMath::RandRange(0.f, MaxOffset);
    Offset.Z = 0.f;
    return CurrentCenter + Offset;
}

bool ASafeZoneManager::IsInSafeZone(FVector Location) const
{
    return FVector::Dist(Location, CurrentZoneCenter) <= CurrentZoneRadius;
}

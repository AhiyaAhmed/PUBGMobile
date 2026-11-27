#include "BotAIController.h"
#include "PUBGCharacter.h"
#include "HealthComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

const FName ABotAIController::TargetActorKey = "TargetActor";
const FName ABotAIController::LastKnownLocationKey = "LastKnownLocation";
const FName ABotAIController::IsInCombatKey = "IsInCombat";
const FName ABotAIController::HasLootNearbyKey = "HasLootNearby";
const FName ABotAIController::LootTargetKey = "LootTarget";
const FName ABotAIController::IsInSafeZoneKey = "IsInSafeZone";
const FName ABotAIController::ShouldUseVehicleKey = "ShouldUseVehicle";
const FName ABotAIController::VehicleTargetKey = "VehicleTarget";

ABotAIController::ABotAIController()
{
    PrimaryActorTick.bCanEverTick = true;

    // Perception
    UAIPerceptionComponent* Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception"));
    SetPerceptionComponent(*Perception);

    UAISenseConfig_Sight* Sight = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight"));
    Sight->SightRadius = SightRange;
    Sight->LoseSightRadius = SightRange * 1.2f;
    Sight->PeripheralVisionAngleDegrees = FieldOfView;
    Sight->DetectionByAffiliation.bDetectEnemies = true;
    Sight->DetectionByAffiliation.bDetectNeutrals = false;
    Sight->DetectionByAffiliation.bDetectFriendlies = false;
    Perception->ConfigureSense(*Sight);

    UAISenseConfig_Hearing* Hearing = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing"));
    Hearing->HearingRange = HearingRange;
    Hearing->DetectionByAffiliation.bDetectEnemies = true;
    Perception->ConfigureSense(*Hearing);

    Perception->SetDominantSense(UAISense_Sight::StaticClass());
}

void ABotAIController::BeginPlay()
{
    Super::BeginPlay();
    Blackboard = GetBlackboardComponent();

    if (BotBehaviorTree && Blackboard)
    {
        RunBehaviorTree(BotBehaviorTree);
    }

    SetDifficulty(Difficulty);
}

void ABotAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    BehaviorTimer += DeltaTime;
    if (BehaviorTimer >= BehaviorInterval)
    {
        BehaviorTimer = 0.f;
        UpdatePerception();
        UpdateBehavior();
    }
}

void ABotAIController::SetDifficulty(EBotDifficulty Diff)
{
    Difficulty = Diff;
    switch (Diff)
    {
        case EBotDifficulty::Easy:
            ReactionTime = 0.8f; Accuracy = 0.3f; Aggression = 0.3f; LootPriority = 0.7f;
            SightRange = 3000.f; HearingRange = 1500.f;
            break;
        case EBotDifficulty::Medium:
            ReactionTime = 0.5f; Accuracy = 0.5f; Aggression = 0.5f; LootPriority = 0.5f;
            SightRange = 5000.f; HearingRange = 3000.f;
            break;
        case EBotDifficulty::Hard:
            ReactionTime = 0.3f; Accuracy = 0.7f; Aggression = 0.7f; LootPriority = 0.4f;
            SightRange = 7000.f; HearingRange = 4000.f;
            break;
        case EBotDifficulty::Expert:
            ReactionTime = 0.15f; Accuracy = 0.9f; Aggression = 0.9f; LootPriority = 0.3f;
            SightRange = 10000.f; HearingRange = 6000.f;
            break;
    }
}

void ABotAIController::UpdatePerception()
{
    FindNearestEnemy();
    FindNearestLoot();
    CheckSafeZone();
    CheckVehicles();
}

void ABotAIController::FindNearestEnemy()
{
    APUBGCharacter* Bot = Cast<APUBGCharacter>(GetPawn());
    if (!Bot) return;

    float NearestDist = SightRange;
    APUBGCharacter* NearestEnemy = nullptr;

    TArray<AActor*> Players;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APUBGCharacter::StaticClass(), Players);

    for (AActor* Actor : Players)
    {
        APUBGCharacter* Player = Cast<APUBGCharacter>(Actor);
        if (!Player || Player == Bot) continue;
        if (!Player->HealthComp->IsAlive()) continue;

        float Dist = FVector::Dist(Bot->GetActorLocation(), Player->GetActorLocation());
        if (Dist < NearestDist)
        {
            // Line of sight check
            FHitResult Hit;
            FCollisionQueryParams Params;
            Params.AddIgnoredActor(Bot);
            if (GetWorld()->LineTraceSingleByChannel(Hit, Bot->GetActorLocation(), Player->GetActorLocation(), ECC_Visibility, Params))
            {
                if (Hit.GetActor() == Player)
                {
                    NearestDist = Dist;
                    NearestEnemy = Player;
                }
            }
        }
    }

    CurrentTarget = NearestEnemy;
    if (Blackboard)
    {
        Blackboard->SetValueAsObject(TargetActorKey, NearestEnemy);
        Blackboard->SetValueAsBool(IsInCombatKey, NearestEnemy != nullptr);
        if (NearestEnemy)
            Blackboard->SetValueAsVector(LastKnownLocationKey, NearestEnemy->GetActorLocation());
    }
}

void ABotAIController::FindNearestLoot()
{
    APUBGCharacter* Bot = Cast<APUBGCharacter>(GetPawn());
    if (!Bot) return;

    float NearestDist = 2000.f;
    AActor* NearestLoot = nullptr;

    TArray<AActor*> LootItems;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), "Loot", LootItems);

    for (AActor* Item : LootItems)
    {
        float Dist = FVector::Dist(Bot->GetActorLocation(), Item->GetActorLocation());
        if (Dist < NearestDist)
        {
            NearestDist = Dist;
            NearestLoot = Item;
        }
    }

    if (Blackboard)
    {
        Blackboard->SetValueAsBool(HasLootNearbyKey, NearestLoot != nullptr);
        Blackboard->SetValueAsObject(LootTargetKey, NearestLoot);
    }
}

void ABotAIController::CheckSafeZone()
{
    // Check if bot is in safe zone
    // (SafeZoneManager reference needed)
}

void ABotAIController::CheckVehicles()
{
    // Check for nearby vehicles
}

void ABotAIController::UpdateBehavior()
{
    // Behavior logic handled by Behavior Tree
}

#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "BotAIController.generated.h"

class UBehaviorTree;
class UBlackboardComponent;
class APUBGCharacter;

UENUM(BlueprintType)
enum class EBotDifficulty : uint8 { Easy, Medium, Hard, Expert };

UCLASS()
class PUBGMOBILE_API ABotAIController : public AAIController
{
    GENERATED_BODY()
public:
    ABotAIController();

    UFUNCTION(BlueprintCallable) void SetDifficulty(EBotDifficulty Diff);
    UFUNCTION(BlueprintCallable) void SetTarget(APUBGCharacter* Target);
    UFUNCTION(BlueprintPure) APUBGCharacter* GetTarget() const { return CurrentTarget; }
    UFUNCTION(BlueprintPure) EBotDifficulty GetDifficulty() const { return Difficulty; }

    // Blackboard keys
    static const FName TargetActorKey;
    static const FName LastKnownLocationKey;
    static const FName IsInCombatKey;
    static const FName HasLootNearbyKey;
    static const FName LootTargetKey;
    static const FName IsInSafeZoneKey;
    static const FName ShouldUseVehicleKey;
    static const FName VehicleTargetKey;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    void UpdatePerception();
    void UpdateBehavior();
    void FindNearestEnemy();
    void FindNearestLoot();
    void CheckSafeZone();
    void CheckVehicles();

    UPROPERTY(EditDefaultsOnly) UBehaviorTree* BotBehaviorTree;
    UPROPERTY() UBlackboardComponent* Blackboard;

    EBotDifficulty Difficulty = EBotDifficulty::Medium;
    APUBGCharacter* CurrentTarget = nullptr;
    float ReactionTime = 0.3f;
    float Accuracy = 0.5f;
    float Aggression = 0.5f;
    float LootPriority = 0.5f;

    // Perception
    float SightRange = 5000.f;
    float HearingRange = 3000.f;
    float FieldOfView = 90.f;

    float BehaviorTimer = 0.f;
    float BehaviorInterval = 0.5f;
};

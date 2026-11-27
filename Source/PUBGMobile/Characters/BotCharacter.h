#pragma once
#include "CoreMinimal.h"
#include "PUBGCharacter.h"
#include "BotCharacter.generated.h"

class ABotAIController;
class UBehaviorTree;

UCLASS()
class PUBGMOBILE_API ABotCharacter : public APUBGCharacter
{
    GENERATED_BODY()
public:
    ABotCharacter();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable) void SetBotDifficulty(int32 Difficulty);
    UFUNCTION(BlueprintCallable) void SetBotName(FString Name);
    UFUNCTION(BlueprintPure) FString GetBotName() const { return BotName; }
    UFUNCTION(BlueprintPure) int32 GetBotDifficulty() const { return BotDifficulty; }

    UPROPERTY(EditDefaultsOnly, Category="AI") UBehaviorTree* BotBehaviorTree;
    UPROPERTY(EditDefaultsOnly, Category="AI") int32 BotDifficulty = 1;

protected:
    virtual void OnDeath() override;

    FString BotName = "Bot";
    float BotSkill = 0.5f;
    ABotAIController* BotController = nullptr;
};

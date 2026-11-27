#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "PUBGGameState.generated.h"

UCLASS()
class PUBGMOBILE_API APUBGGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    APUBGGameState();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(Replicated) int32 AlivePlayers = 100;
    UPROPERTY(Replicated) int32 AliveTeams = 25;
    UPROPERTY(Replicated) float MatchTime = 0.f;
    UPROPERTY(Replicated) int32 CurrentPhase = 0;
    UPROPERTY(Replicated) FVector ZoneCenter = FVector::ZeroVector;
    UPROPERTY(Replicated) float ZoneRadius = 4000.f;
    UPROPERTY(Replicated) float NextZoneRadius = 3000.f;
    UPROPERTY(Replicated) int32 CurrentZonePhase = 0;

    UFUNCTION(BlueprintPure) int32 GetAlivePlayers() const { return AlivePlayers; }
    UFUNCTION(BlueprintPure) int32 GetAliveTeams() const { return AliveTeams; }
    UFUNCTION(BlueprintPure) float GetMatchTime() const { return MatchTime; }
    UFUNCTION(BlueprintPure) int32 GetCurrentPhase() const { return CurrentPhase; }
};

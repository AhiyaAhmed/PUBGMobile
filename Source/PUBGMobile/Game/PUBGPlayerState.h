#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "PUBGPlayerState.generated.h"

UCLASS()
class PUBGMOBILE_API APUBGPlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    APUBGPlayerState();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(Replicated) int32 Kills = 0;
    UPROPERTY(Replicated) int32 Assists = 0;
    UPROPERTY(Replicated) int32 DamageDealt = 0;
    UPROPERTY(Replicated) int32 SurvivalTime = 0;
    UPROPERTY(Replicated) int32 Rank = 0;
    UPROPERTY(Replicated) bool bIsAlive = true;
    UPROPERTY(Replicated) bool bIsKnockedDown = false;
    UPROPERTY(Replicated) FString PlayerName;

    UFUNCTION(Server, Reliable) void ServerAddKill();
    UFUNCTION(Server, Reliable) void ServerAddDamage(int32 Amount);
    UFUNCTION(Server, Reliable) void ServerSetAlive(bool bAlive);

    UFUNCTION(BlueprintCallable) void AddKill() { Kills++; }
    UFUNCTION(BlueprintCallable) void AddAssist() { Assists++; }
    UFUNCTION(BlueprintCallable) void AddDamage(int32 Amount) { DamageDealt += Amount; }
};

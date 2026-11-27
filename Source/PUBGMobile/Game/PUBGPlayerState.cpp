#include "PUBGPlayerState.h"
#include "Net/UnrealNetwork.h"

APUBGPlayerState::APUBGPlayerState()
{
    bReplicates = true;
}

void APUBGPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(APUBGPlayerState, Kills);
    DOREPLIFETIME(APUBGPlayerState, Assists);
    DOREPLIFETIME(APUBGPlayerState, DamageDealt);
    DOREPLIFETIME(APUBGPlayerState, SurvivalTime);
    DOREPLIFETIME(APUBGPlayerState, Rank);
    DOREPLIFETIME(APUBGPlayerState, bIsAlive);
    DOREPLIFETIME(APUBGPlayerState, bIsKnockedDown);
    DOREPLIFETIME(APUBGPlayerState, PlayerName);
}

void APUBGPlayerState::ServerAddKill_Implementation()
{
    Kills++;
}

void APUBGPlayerState::ServerAddDamage_Implementation(int32 Amount)
{
    DamageDealt += Amount;
}

void APUBGPlayerState::ServerSetAlive_Implementation(bool bAlive)
{
    bIsAlive = bAlive;
}

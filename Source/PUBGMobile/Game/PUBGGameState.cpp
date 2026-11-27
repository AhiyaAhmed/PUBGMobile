#include "PUBGGameState.h"
#include "Net/UnrealNetwork.h"

APUBGGameState::APUBGGameState()
{
    bReplicates = true;
}

void APUBGGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(APUBGGameState, AlivePlayers);
    DOREPLIFETIME(APUBGGameState, AliveTeams);
    DOREPLIFETIME(APUBGGameState, MatchTime);
    DOREPLIFETIME(APUBGGameState, CurrentPhase);
    DOREPLIFETIME(APUBGGameState, ZoneCenter);
    DOREPLIFETIME(APUBGGameState, ZoneRadius);
    DOREPLIFETIME(APUBGGameState, NextZoneRadius);
    DOREPLIFETIME(APUBGGameState, CurrentZonePhase);
}

#include "PUBGGameMode.h"
#include "PUBGCharacter.h"
#include "BotCharacter.h"
#include "PUBGPlayerState.h"
#include "LootManager.h"
#include "SafeZoneManager.h"
#include "VehicleManager.h"
#include "AirDropManager.h"
#include "RedZoneManager.h"
#include "PlaneDrop.h"
#include "ParachuteDrop.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

APUBGGameMode::APUBGGameMode()
{
    DefaultPawnClass = APUBGCharacter::StaticClass();
    PlayerStateClass = APUBGPlayerState::StaticClass();
    bStartPlayersAsSpectators = false;
}

void APUBGGameMode::BeginPlay()
{
    Super::BeginPlay();

    // Spawn managers
    FActorSpawnParameters Params;
    LootManager = GetWorld()->SpawnActor<ALootManager>(ALootManager::StaticClass(), Params);
    SafeZoneManager = GetWorld()->SpawnActor<ASafeZoneManager>(ASafeZoneManager::StaticClass(), Params);
    VehicleManager = GetWorld()->SpawnActor<AVehicleManager>(AVehicleManager::StaticClass(), Params);
    AirDropManager = GetWorld()->SpawnActor<AAirDropManager>(AAirDropManager::StaticClass(), Params);
    RedZoneManager = GetWorld()->SpawnActor<ARedZoneManager>(ARedZoneManager::StaticClass(), Params);

    // Start match after players join
    if (GetNumPlayers() >= MinPlayersToStart)
    {
        StartMatch();
    }
}

void APUBGGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bMatchStarted && !bMatchEnded)
    {
        MatchTimer += DeltaTime;
        if (MatchTimer >= MatchTimeLimit)
        {
            // Time's up - highest rank wins
            EndMatch(nullptr);
        }

        // Check win condition
        int32 AliveCount = AlivePlayers.Num() + AliveBots.Num();
        if (AliveCount <= 1)
        {
            APUBGCharacter* Winner = AlivePlayers.Num() > 0 ? AlivePlayers[0] : nullptr;
            EndMatch(Winner);
        }
    }
}

void APUBGGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    // Spawn player pawn
    // (Handled by default spawn)

    if (GetNumPlayers() >= MinPlayersToStart && !bMatchStarted)
    {
        StartMatch();
    }
}

void APUBGGameMode::Logout(AController* Exiting)
{
    Super::Logout(Exiting);

    // Remove from alive list
    APUBGCharacter* Char = Cast<APUBGCharacter>(Exiting->GetPawn());
    if (Char)
    {
        AlivePlayers.Remove(Char);
    }
}

void APUBGGameMode::StartMatch()
{
    bMatchStarted = true;
    MatchTimer = 0.f;
    CurrentPhase = 1; // Plane phase

    // Spawn bots
    SpawnBots(BotCount);

    // Spawn plane
    SpawnPlane();
    StartPlanePhase();
}

void APUBGGameMode::SpawnPlayers()
{
    // Players already spawned via PostLogin
}

void APUBGGameMode::SpawnBots(int32 Count)
{
    TArray<AActor*> PlayerStarts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);

    for (int32 i = 0; i < Count; i++)
    {
        FVector SpawnLocation = FVector::ZeroVector;
        if (PlayerStarts.Num() > 0)
        {
            int32 Idx = FMath::RandRange(0, PlayerStarts.Num() - 1);
            SpawnLocation = PlayerStarts[Idx]->GetActorLocation();
        }

        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        ABotCharacter* Bot = GetWorld()->SpawnActor<ABotCharacter>(ABotCharacter::StaticClass(), SpawnLocation, FRotator::ZeroRotator, Params);
        if (Bot)
        {
            AliveBots.Add(Bot);
        }
    }
}

void APUBGGameMode::SpawnPlane()
{
    if (PlaneClass)
    {
        FActorSpawnParameters Params;
        Plane = GetWorld()->SpawnActor<APlaneDrop>(PlaneClass, Params);
        if (Plane)
        {
            FVector Start = FVector(-10000, 0, 5000);
            FVector End = FVector(10000, 0, 5000);
            Plane->StartFlight(Start, End);
        }
    }
}

void APUBGGameMode::StartPlanePhase()
{
    CurrentPhase = 1;
    // Players are in plane, waiting to jump
}

void APUBGGameMode::StartParachutePhase()
{
    CurrentPhase = 2;
    // Players are parachuting
}

void APUBGGameMode::StartGameplayPhase()
{
    CurrentPhase = 3;
    // Start safe zone
    if (SafeZoneManager)
    {
        SafeZoneManager->StartZoneSequence();
    }
}

void APUBGGameMode::OnPlayerKilled(APUBGCharacter* Killer, APUBGCharacter* Victim)
{
    if (Victim)
    {
        AlivePlayers.Remove(Victim);

        // Update killer stats
        if (Killer)
        {
            if (APUBGPlayerState* PS = Killer->GetPlayerState<APUBGPlayerState>())
            {
                PS->ServerAddKill();
            }
        }

        // Update victim state
        if (APUBGPlayerState* PS = Victim->GetPlayerState<APUBGPlayerState>())
        {
            PS->ServerSetAlive(false);
        }
    }
}

void APUBGGameMode::OnBotKilled(ABotCharacter* Bot)
{
    if (Bot)
    {
        AliveBots.Remove(Bot);
    }
}

void APUBGGameMode::EndMatch(APUBGCharacter* Winner)
{
    bMatchEnded = true;
    CurrentPhase = 4;

    // Set ranks
    // Show results screen
    // ...
}

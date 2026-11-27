#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PUBGGameMode.generated.h"

class ALootManager;
class ASafeZoneManager;
class AVehicleManager;
class AAirDropManager;
class ARedZoneManager;
class APlaneDrop;

UCLASS()
class PUBGMOBILE_API APUBGGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    APUBGGameMode();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;

    UFUNCTION(BlueprintCallable) void StartMatch();
    UFUNCTION(BlueprintCallable) void EndMatch(APUBGCharacter* Winner);
    UFUNCTION(BlueprintCallable) void OnPlayerKilled(APUBGCharacter* Killer, APUBGCharacter* Victim);
    UFUNCTION(BlueprintCallable) void OnBotKilled(ABotCharacter* Bot);
    UFUNCTION(BlueprintCallable) void SpawnPlayers();
    UFUNCTION(BlueprintCallable) void SpawnBots(int32 Count);

    UPROPERTY(EditDefaultsOnly, Category="Match") int32 MaxPlayers = 100;
    UPROPERTY(EditDefaultsOnly, Category="Match") int32 MinPlayersToStart = 1;
    UPROPERTY(EditDefaultsOnly, Category="Match") float MatchTimeLimit = 1800.f;
    UPROPERTY(EditDefaultsOnly, Category="Match") int32 BotCount = 99;
    UPROPERTY(EditDefaultsOnly, Category="Match") TSubclassOf<APlaneDrop> PlaneClass;

    UPROPERTY() ALootManager* LootManager;
    UPROPERTY() ASafeZoneManager* SafeZoneManager;
    UPROPERTY() AVehicleManager* VehicleManager;
    UPROPERTY() AAirDropManager* AirDropManager;
    UPROPERTY() ARedZoneManager* RedZoneManager;
    UPROPERTY() APlaneDrop* Plane;

    UPROPERTY() TArray<APUBGCharacter*> AlivePlayers;
    UPROPERTY() TArray<ABotCharacter*> AliveBots;

protected:
    void SpawnPlane();
    void StartPlanePhase();
    void StartParachutePhase();
    void StartGameplayPhase();

    bool bMatchStarted = false;
    bool bMatchEnded = false;
    float MatchTimer = 0.f;
    int32 CurrentPhase = 0; // 0=Waiting, 1=Plane, 2=Parachute, 3=Gameplay, 4=Ended
};

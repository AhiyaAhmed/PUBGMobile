#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SaveGameManager.generated.h"

UCLASS()
class USaveGameData : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() FString PlayerName;
    UPROPERTY() int32 Level = 1;
    UPROPERTY() int32 XP = 0;
    UPROPERTY() int32 TotalKills = 0;
    UPROPERTY() int32 TotalWins = 0;
    UPROPERTY() int32 TotalMatches = 0;
    UPROPERTY() float LookSensitivity = 1.f;
    UPROPERTY() float AimSensitivity = 1.f;
    UPROPERTY() int32 GraphicsQuality = 2;
    UPROPERTY() bool bGyroscopeEnabled = false;
    UPROPERTY() bool bAutoFireEnabled = true;
    UPROPERTY() float MasterVolume = 1.f;
    UPROPERTY() float MusicVolume = 0.7f;
    UPROPERTY() float SFXVolume = 1.f;
    UPROPERTY() TArray<FString> UnlockedItems;
};

UCLASS()
class PUBGMOBILE_API USaveGameManager : public UObject
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable) static USaveGameData* LoadGame();
    UFUNCTION(BlueprintCallable) static void SaveGame(USaveGameData* Data);
    UFUNCTION(BlueprintCallable) static bool DoesSaveExist();

    static const FString SaveSlotName;
    static const int32 SaveUserIndex;
};

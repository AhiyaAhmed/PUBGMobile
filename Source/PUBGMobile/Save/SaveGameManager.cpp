#include "SaveGameManager.h"
#include "Kismet/GameplayStatics.h"

const FString USaveGameManager::SaveSlotName = "ShadowStrikeSave";
const int32 USaveGameManager::SaveUserIndex = 0;

USaveGameData* USaveGameManager::LoadGame()
{
    if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex))
    {
        USaveGame* LoadedGame = UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex);
        if (USaveGameData* SaveData = Cast<USaveGameData>(LoadedGame))
        {
            return SaveData;
        }
    }
    return NewObject<USaveGameData>();
}

void USaveGameManager::SaveGame(USaveGameData* Data)
{
    UGameplayStatics::SaveGameToSlot(Data, SaveSlotName, SaveUserIndex);
}

bool USaveGameManager::DoesSaveExist()
{
    return UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex);
}

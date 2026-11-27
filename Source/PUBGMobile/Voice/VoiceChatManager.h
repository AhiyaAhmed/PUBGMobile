#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoiceChatManager.generated.h"

UENUM(BlueprintType)
enum class EVoiceMode : uint8 { All, Team, None };

UCLASS()
class PUBGMOBILE_API AVoiceChatManager : public AActor
{
    GENERATED_BODY()
public:
    AVoiceChatManager();

    UFUNCTION(BlueprintCallable) void StartVoiceChat();
    UFUNCTION(BlueprintCallable) void StopVoiceChat();
    UFUNCTION(BlueprintCallable) void MutePlayer(FString PlayerId);
    UFUNCTION(BlueprintCallable) void UnmutePlayer(FString PlayerId);
    UFUNCTION(BlueprintCallable) void SetVoiceMode(EVoiceMode Mode);
    UFUNCTION(BlueprintCallable) void SetMicrophoneVolume(float Volume);
    UFUNCTION(BlueprintCallable) void SetSpeakerVolume(float Volume);
    UFUNCTION(BlueprintCallable) void PushToTalk(bool bPressed);

    UFUNCTION(BlueprintPure) bool IsVoiceChatActive() const { return bVoiceActive; }
    UFUNCTION(BlueprintPure) EVoiceMode GetCurrentMode() const { return CurrentMode; }

protected:
    virtual void BeginPlay() override;

    bool bVoiceActive = false;
    EVoiceMode CurrentMode = EVoiceMode::Team;
    float MicrophoneVolume = 1.f;
    float SpeakerVolume = 1.f;
    bool bPushToTalk = false;
    bool bIsTalking = false;

    TSet<FString> MutedPlayers;
};

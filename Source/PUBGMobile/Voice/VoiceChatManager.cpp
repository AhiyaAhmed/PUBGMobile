#include "VoiceChatManager.h"
#include "OnlineSubsystem.h"
#include "Interfaces/VoiceInterface.h"

AVoiceChatManager::AVoiceChatManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AVoiceChatManager::BeginPlay()
{
    Super::BeginPlay();

    // Initialize OnlineSubsystem Voice
    IOnlineSubsystem* OSS = IOnlineSubsystem::Get();
    if (OSS)
    {
        IVoiceInterface* Voice = OSS->GetVoiceInterface();
        if (Voice)
        {
            Voice->StartNetworkedVoice(0);
        }
    }
}

void AVoiceChatManager::StartVoiceChat()
{
    bVoiceActive = true;
    IOnlineSubsystem* OSS = IOnlineSubsystem::Get();
    if (OSS)
    {
        IVoiceInterface* Voice = OSS->GetVoiceInterface();
        if (Voice) Voice->StartNetworkedVoice(0);
    }
}

void AVoiceChatManager::StopVoiceChat()
{
    bVoiceActive = false;
    IOnlineSubsystem* OSS = IOnlineSubsystem::Get();
    if (OSS)
    {
        IVoiceInterface* Voice = OSS->GetVoiceInterface();
        if (Voice) Voice->StopNetworkedVoice(0);
    }
}

void AVoiceChatManager::MutePlayer(FString PlayerId)
{
    MutedPlayers.Add(PlayerId);
}

void AVoiceChatManager::UnmutePlayer(FString PlayerId)
{
    MutedPlayers.Remove(PlayerId);
}

void AVoiceChatManager::SetVoiceMode(EVoiceMode Mode)
{
    CurrentMode = Mode;
}

void AVoiceChatManager::SetMicrophoneVolume(float Volume)
{
    MicrophoneVolume = FMath::Clamp(Volume, 0.f, 1.f);
}

void AVoiceChatManager::SetSpeakerVolume(float Volume)
{
    SpeakerVolume = FMath::Clamp(Volume, 0.f, 1.f);
}

void AVoiceChatManager::PushToTalk(bool bPressed)
{
    bIsTalking = bPressed;
    if (bPushToTalk && !bPressed)
    {
        // Stop transmitting
    }
}

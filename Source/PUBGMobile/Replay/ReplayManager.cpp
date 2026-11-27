#include "ReplayManager.h"
#include "PUBGCharacter.h"
#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"

AReplayManager::AReplayManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AReplayManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bRecording)
    {
        RecordTimer += DeltaTime;
        if (RecordTimer >= RecordInterval)
        {
            RecordTimer = 0.f;
            RecordFrame(DeltaTime);
        }
    }

    if (bPlaying && !bPaused)
    {
        PlaybackFrame(DeltaTime);
    }
}

void AReplayManager::StartRecording(APUBGCharacter* Player)
{
    RecordedPlayer = Player;
    CurrentReplay.Frames.Empty();
    CurrentReplay.TotalDuration = 0.f;
    bRecording = true;
}

void AReplayManager::StopRecording()
{
    bRecording = false;
    CurrentReplay.TotalDuration = CurrentReplay.Frames.Num() * RecordInterval;
}

void AReplayManager::RecordFrame(float DeltaTime)
{
    if (!RecordedPlayer) return;

    FReplayFrame Frame;
    Frame.Timestamp = CurrentReplay.TotalDuration;
    Frame.Location = RecordedPlayer->GetActorLocation();
    Frame.Rotation = RecordedPlayer->GetActorRotation();
    Frame.Velocity = RecordedPlayer->GetVelocity();
    Frame.Health = RecordedPlayer->HealthComp->GetCurrentHealth();

    if (RecordedPlayer->GetEquippedWeapon())
        Frame.Ammo = RecordedPlayer->GetEquippedWeapon()->GetCurrentAmmo();

    CurrentReplay.Frames.Add(Frame);
    CurrentReplay.TotalDuration += RecordInterval;
}

void AReplayManager::SaveReplay(FString MatchId)
{
    CurrentReplay.MatchId = MatchId;
    // Save to file (JSON or binary)
    FString SavePath = FPaths::ProjectSavedDir() + "Replays/" + MatchId + ".replay";
    // FFileHelper::SaveStringToFile(...)
}

void AReplayManager::LoadReplay(FString MatchId)
{
    // Load from file
    // Parse replay data
}

void AReplayManager::PlayReplay()
{
    bPlaying = true;
    bPaused = false;
    PlaybackTime = 0.f;
    CurrentFrameIndex = 0;
}

void AReplayManager::PauseReplay()
{
    bPaused = !bPaused;
}

void AReplayManager::SeekToTime(float Time)
{
    PlaybackTime = FMath::Clamp(Time, 0.f, CurrentReplay.TotalDuration);
    CurrentFrameIndex = FMath::FloorToInt(PlaybackTime / RecordInterval);
    CurrentFrameIndex = FMath::Clamp(CurrentFrameIndex, 0, CurrentReplay.Frames.Num() - 1);
}

void AReplayManager::SetPlaybackSpeed(float Speed)
{
    PlaybackSpeed = FMath::Clamp(Speed, 0.25f, 4.f);
}

void AReplayManager::PlaybackFrame(float DeltaTime)
{
    if (CurrentReplay.Frames.Num() == 0) return;

    PlaybackTime += DeltaTime * PlaybackSpeed;

    if (PlaybackTime >= CurrentReplay.TotalDuration)
    {
        bPlaying = false;
        return;
    }

    CurrentFrameIndex = FMath::FloorToInt(PlaybackTime / RecordInterval);
    CurrentFrameIndex = FMath::Clamp(CurrentFrameIndex, 0, CurrentReplay.Frames.Num() - 1);

    FReplayFrame& Frame = CurrentReplay.Frames[CurrentFrameIndex];

    // Apply to spectator camera
    // (Update camera position/rotation based on frame data)
}

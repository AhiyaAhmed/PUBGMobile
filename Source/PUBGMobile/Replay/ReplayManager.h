#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ReplayManager.generated.h"

USTRUCT(BlueprintType)
struct FReplayFrame
{
    GENERATED_BODY()
    UPROPERTY() float Timestamp = 0.f;
    UPROPERTY() FVector Location = FVector::ZeroVector;
    UPROPERTY() FRotator Rotation = FRotator::ZeroRotator;
    UPROPERTY() FVector Velocity = FVector::ZeroVector;
    UPROPERTY() FName Action = NAME_None;
    UPROPERTY() int32 Health = 100;
    UPROPERTY() int32 Ammo = 30;
};

USTRUCT(BlueprintType)
struct FReplayData
{
    GENERATED_BODY()
    UPROPERTY() FString MatchId;
    UPROPERTY() FString PlayerName;
    UPROPERTY() TArray<FReplayFrame> Frames;
    UPROPERTY() float TotalDuration = 0.f;
    UPROPERTY() int32 Kills = 0;
    UPROPERTY() int32 Rank = 0;
};

UCLASS()
class PUBGMOBILE_API AReplayManager : public AActor
{
    GENERATED_BODY()
public:
    AReplayManager();

    UFUNCTION(BlueprintCallable) void StartRecording(APUBGCharacter* Player);
    UFUNCTION(BlueprintCallable) void StopRecording();
    UFUNCTION(BlueprintCallable) void SaveReplay(FString MatchId);
    UFUNCTION(BlueprintCallable) void LoadReplay(FString MatchId);
    UFUNCTION(BlueprintCallable) void PlayReplay();
    UFUNCTION(BlueprintCallable) void PauseReplay();
    UFUNCTION(BlueprintCallable) void SeekToTime(float Time);
    UFUNCTION(BlueprintCallable) void SetPlaybackSpeed(float Speed);

    UFUNCTION(BlueprintPure) bool IsRecording() const { return bRecording; }
    UFUNCTION(BlueprintPure) bool IsPlaying() const { return bPlaying; }
    UFUNCTION(BlueprintPure) float GetPlaybackTime() const { return PlaybackTime; }

protected:
    virtual void Tick(float DeltaTime) override;

    void RecordFrame(float DeltaTime);
    void PlaybackFrame(float DeltaTime);

    bool bRecording = false;
    bool bPlaying = false;
    bool bPaused = false;
    float RecordTimer = 0.f;
    float RecordInterval = 0.1f; // 10 FPS recording
    float PlaybackTime = 0.f;
    float PlaybackSpeed = 1.f;

    APUBGCharacter* RecordedPlayer = nullptr;
    FReplayData CurrentReplay;
    int32 CurrentFrameIndex = 0;
};

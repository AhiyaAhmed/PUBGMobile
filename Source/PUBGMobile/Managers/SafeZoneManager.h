#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SafeZoneManager.generated.h"

USTRUCT(BlueprintType)
struct FZonePhase
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) float ShrinkTime = 120.f;      // জোন সংকুচিত হতে সময়
    UPROPERTY(EditAnywhere) float WaitTime = 60.f;          // অপেক্ষা সময়
    UPROPERTY(EditAnywhere) float DamagePerSecond = 1.f;    // জোন ড্যামেজ
    UPROPERTY(EditAnywhere) float SafeRadius = 4000.f;      // সেফ জোন রেডিয়াস
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnZonePhaseChanged, int32, Phase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnZoneShrinking, FVector, Center, float, Radius);

UCLASS()
class PUBGMOBILE_API ASafeZoneManager : public AActor
{
    GENERATED_BODY()
public:
    ASafeZoneManager();

    UFUNCTION(BlueprintCallable) void StartZoneSequence();
    UFUNCTION(BlueprintCallable) void AdvancePhase();
    UFUNCTION(BlueprintCallable) void SetZoneCenter(FVector NewCenter);

    UFUNCTION(BlueprintPure) FVector GetZoneCenter() const { return CurrentZoneCenter; }
    UFUNCTION(BlueprintPure) float GetZoneRadius() const { return CurrentZoneRadius; }
    UFUNCTION(BlueprintPure) float GetNextZoneRadius() const { return NextZoneRadius; }
    UFUNCTION(BlueprintPure) int32 GetCurrentPhase() const { return CurrentPhase; }
    UFUNCTION(BlueprintPure) float GetDamagePerSecond() const { return CurrentDamage; }
    UFUNCTION(BlueprintPure) bool IsInSafeZone(FVector Location) const;

    UPROPERTY(EditAnywhere, Category="Zone") TArray<FZonePhase> Phases;
    UPROPERTY(EditAnywhere, Category="Zone") float InitialRadius = 4000.f;

    UPROPERTY(BlueprintAssignable) FOnZonePhaseChanged OnZonePhaseChanged;
    UPROPERTY(BlueprintAssignable) FOnZoneShrinking OnZoneShrinking;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    void UpdateZone(float DeltaTime);
    void ShrinkZone(float DeltaTime);
    void ApplyZoneDamage();
    FVector GenerateRandomCenter(FVector CurrentCenter, float MaxOffset);

    int32 CurrentPhase = 0;
    float PhaseTimer = 0.f;
    bool bIsShrinking = false;
    float ShrinkProgress = 0.f;

    FVector CurrentZoneCenter = FVector::ZeroVector;
    float CurrentZoneRadius = 4000.f;
    float NextZoneRadius = 3000.f;
    FVector NextZoneCenter = FVector::ZeroVector;
    float CurrentDamage = 0.f;

    // Visual
    UPROPERTY() UParticleSystemComponent* ZoneVisual;
    UPROPERTY() UParticleSystemComponent* ZoneBoundary;
};

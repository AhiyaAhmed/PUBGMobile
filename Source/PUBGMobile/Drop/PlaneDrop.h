#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlaneDrop.generated.h"

class AParachuteDrop;

UCLASS()
class PUBGMOBILE_API APlaneDrop : public AActor
{
    GENERATED_BODY()
public:
    APlaneDrop();

    UFUNCTION(BlueprintCallable) void StartFlight(FVector Start, FVector End);
    UFUNCTION(BlueprintCallable) void SpawnParachuteDrop(FVector Location);

protected:
    virtual void Tick(float DeltaTime) override;
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly) float FlightSpeed = 10000.f;
    UPROPERTY(EditDefaultsOnly) TSubclassOf<AParachuteDrop> ParachuteClass;

    bool bFlying = false;
    FVector FlightStart = FVector::ZeroVector;
    FVector FlightEnd = FVector::ZeroVector;
    float FlightProgress = 0.f;
    float FlightDuration = 0.f;
};

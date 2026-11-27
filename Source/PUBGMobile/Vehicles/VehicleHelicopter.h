#pragma once
#include "CoreMinimal.h"
#include "VehicleBase.h"
#include "VehicleHelicopter.generated.h"

UCLASS()
class PUBGMOBILE_API AVehicleHelicopter : public AVehicleBase
{
    GENERATED_BODY()
public:
    AVehicleHelicopter();
    UFUNCTION(BlueprintCallable) void ApplyLift(float Value);
    UFUNCTION(BlueprintCallable) void ApplyYaw(float Value);
protected:
    virtual void BeginPlay() override;
    virtual void UpdatePhysics(float DeltaTime) override;

    float LiftSpeed = 50.f;
    float CurrentLift = 0.f;
};

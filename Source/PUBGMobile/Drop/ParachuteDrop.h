#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ParachuteDrop.generated.h"

class APUBGCharacter;
class UStaticMeshComponent;

UCLASS()
class PUBGMOBILE_API AParachuteDrop : public APawn
{
    GENERATED_BODY()
public:
    AParachuteDrop();

    UFUNCTION(BlueprintCallable) void StartDrop(FVector StartLocation, FVector Direction);
    UFUNCTION(BlueprintCallable) void DeployParachute();
    UFUNCTION(BlueprintCallable) void CutParachute();

    UFUNCTION(BlueprintPure) bool IsParachuteDeployed() const { return bParachuteDeployed; }
    UFUNCTION(BlueprintPure) APUBGCharacter* GetPassenger() const { return Passenger; }

protected:
    virtual void Tick(float DeltaTime) override;
    virtual void BeginPlay() override;

    void UpdateDropPhysics(float DeltaTime);

    UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Mesh;
    UPROPERTY() APUBGCharacter* Passenger = nullptr;

    bool bParachuteDeployed = false;
    bool bDropping = false;
    FVector DropDirection = FVector::ForwardVector;
    float DropSpeed = 5000.f;
    float ParachuteSpeed = 1000.f;
    float CurrentSpeed = 0.f;
    float MinDeployHeight = 500.f;
    float GroundHeight = 0.f;
};

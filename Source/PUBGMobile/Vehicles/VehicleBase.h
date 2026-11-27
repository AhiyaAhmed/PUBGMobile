#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "VehicleBase.generated.h"

class UStaticMeshComponent;
class UCameraComponent;
class USpringArmComponent;

UENUM(BlueprintType)
enum class EVehicleType : uint8 { Car, Bike, Boat, Helicopter, Glider };

UCLASS()
class PUBGMOBILE_API AVehicleBase : public APawn
{
    GENERATED_BODY()
public:
    AVehicleBase();

    UFUNCTION(BlueprintCallable) void EnterVehicle(APUBGCharacter* Character);
    UFUNCTION(BlueprintCallable) void ExitVehicle();
    UFUNCTION(BlueprintCallable) void ApplyThrottle(float Value);
    UFUNCTION(BlueprintCallable) void ApplySteering(float Value);
    UFUNCTION(BlueprintCallable) void ApplyBrake(bool bBrake);

    UFUNCTION(BlueprintPure) bool IsOccupied() const { return Occupant != nullptr; }
    UFUNCTION(BlueprintPure) APUBGCharacter* GetOccupant() const { return Occupant; }
    UFUNCTION(BlueprintPure) EVehicleType GetVehicleType() const { return VehicleType; }

    UPROPERTY(EditDefaultsOnly, Category="Vehicle") EVehicleType VehicleType = EVehicleType::Car;
    UPROPERTY(EditDefaultsOnly, Category="Vehicle") float MaxSpeed = 120.f;
    UPROPERTY(EditDefaultsOnly, Category="Vehicle") float Acceleration = 10.f;
    UPROPERTY(EditDefaultsOnly, Category="Vehicle") float BrakeForce = 20.f;
    UPROPERTY(EditDefaultsOnly, Category="Vehicle") float TurnRate = 50.f;
    UPROPERTY(EditDefaultsOnly, Category="Vehicle") float Health = 1000.f;

    UPROPERTY(VisibleAnywhere) UStaticMeshComponent* VehicleMesh;
    UPROPERTY(VisibleAnywhere) USpringArmComponent* CameraArm;
    UPROPERTY(VisibleAnywhere) UCameraComponent* VehicleCamera;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    void UpdatePhysics(float DeltaTime);
    void UpdateCamera(float DeltaTime);

    APUBGCharacter* Occupant = nullptr;
    float CurrentSpeed = 0.f;
    float CurrentSteering = 0.f;
    bool bBraking = false;
};

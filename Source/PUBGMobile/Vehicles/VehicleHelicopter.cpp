#include "VehicleHelicopter.h"

AVehicleHelicopter::AVehicleHelicopter()
{
    VehicleType = EVehicleType::Helicopter;
    MaxSpeed = 200.f;
    Acceleration = 10.f;
    BrakeForce = 15.f;
    TurnRate = 50.f;
    Health = 3000.f;
}

void AVehicleHelicopter::BeginPlay()
{
    Super::BeginPlay();
}

void AVehicleHelicopter::ApplyLift(float Value)
{
    CurrentLift = FMath::Clamp(CurrentLift + Value, -50.f, 50.f);
}

void AVehicleHelicopter::ApplyYaw(float Value)
{
    CurrentSteering = Value;
}

void AVehicleHelicopter::UpdatePhysics(float DeltaTime)
{
    // Helicopter physics (3D movement)
    Super::UpdatePhysics(DeltaTime);

    // Apply lift
    FVector NewLocation = GetActorLocation();
    NewLocation.Z += CurrentLift * DeltaTime;
    SetActorLocation(NewLocation, true);
}

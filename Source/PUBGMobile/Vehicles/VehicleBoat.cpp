#include "VehicleBoat.h"

AVehicleBoat::AVehicleBoat()
{
    VehicleType = EVehicleType::Boat;
    MaxSpeed = 80.f;
    Acceleration = 8.f;
    BrakeForce = 15.f;
    TurnRate = 40.f;
    Health = 1500.f;
}

void AVehicleBoat::BeginPlay()
{
    Super::BeginPlay();
}

void AVehicleBoat::UpdatePhysics(float DeltaTime)
{
    // Boat physics (water-based)
    Super::UpdatePhysics(DeltaTime);
}

#include "VehicleBike.h"

AVehicleBike::AVehicleBike()
{
    VehicleType = EVehicleType::Bike;
    MaxSpeed = 180.f;
    Acceleration = 20.f;
    BrakeForce = 30.f;
    TurnRate = 80.f;
    Health = 500.f;
}

void AVehicleBike::BeginPlay()
{
    Super::BeginPlay();
}

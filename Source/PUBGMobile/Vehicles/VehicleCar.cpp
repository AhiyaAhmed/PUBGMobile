#include "VehicleCar.h"

AVehicleCar::AVehicleCar()
{
    VehicleType = EVehicleType::Car;
    MaxSpeed = 150.f;
    Acceleration = 15.f;
    BrakeForce = 25.f;
    TurnRate = 60.f;
    Health = 2000.f;
}

void AVehicleCar::BeginPlay()
{
    Super::BeginPlay();
}

#include "PlaneDrop.h"
#include "ParachuteDrop.h"
#include "Kismet/GameplayStatics.h"

APlaneDrop::APlaneDrop()
{
    PrimaryActorTick.bCanEverTick = true;
}

void APlaneDrop::BeginPlay()
{
    Super::BeginPlay();
}

void APlaneDrop::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bFlying)
    {
        FlightProgress += DeltaTime / FlightDuration;
        if (FlightProgress >= 1.f)
        {
            bFlying = false;
            Destroy();
            return;
        }

        FVector NewLocation = FMath::Lerp(FlightStart, FlightEnd, FlightProgress);
        SetActorLocation(NewLocation);
    }
}

void APlaneDrop::StartFlight(FVector Start, FVector End)
{
    FlightStart = Start;
    FlightEnd = End;
    FlightDuration = FVector::Dist(Start, End) / FlightSpeed;
    bFlying = true;
    SetActorLocation(Start);
}

void APlaneDrop::SpawnParachuteDrop(FVector Location)
{
    if (ParachuteClass)
    {
        FActorSpawnParameters Params;
        AParachuteDrop* Drop = GetWorld()->SpawnActor<AParachuteDrop>(ParachuteClass, Params);
        if (Drop)
        {
            Drop->StartDrop(Location, (FlightEnd - FlightStart).GetSafeNormal());
        }
    }
}

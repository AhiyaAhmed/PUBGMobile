#include "ParachuteDrop.h"
#include "PUBGCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AParachuteDrop::AParachuteDrop()
{
    PrimaryActorTick.bCanEverTick = true;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;
}

void AParachuteDrop::BeginPlay()
{
    Super::BeginPlay();
}

void AParachuteDrop::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bDropping)
    {
        UpdateDropPhysics(DeltaTime);
    }
}

void AParachuteDrop::StartDrop(FVector StartLocation, FVector Direction)
{
    SetActorLocation(StartLocation);
    DropDirection = Direction;
    bDropping = true;
    CurrentSpeed = DropSpeed;
}

void AParachuteDrop::DeployParachute()
{
    if (bParachuteDeployed) return;
    bParachuteDeployed = true;
    CurrentSpeed = ParachuteSpeed;
}

void AParachuteDrop::CutParachute()
{
    bParachuteDeployed = false;
    CurrentSpeed = DropSpeed;
}

void AParachuteDrop::UpdateDropPhysics(float DeltaTime)
{
    // Move downward
    FVector NewLocation = GetActorLocation();
    NewLocation += FVector(0, 0, -CurrentSpeed) * DeltaTime;
    NewLocation += DropDirection * CurrentSpeed * 0.3f * DeltaTime;

    // Check ground
    FHitResult Hit;
    FCollisionQueryParams Params;
    if (GetWorld()->LineTraceSingleByChannel(Hit, NewLocation, NewLocation + FVector(0,0,-100), ECC_WorldStatic, Params))
    {
        if (Hit.Distance < 100.f)
        {
            // Landed
            bDropping = false;
            if (Passenger)
            {
                Passenger->SetActorLocation(NewLocation);
                Passenger->SetActorHiddenInGame(false);
                Passenger->SetActorEnableCollision(true);
                APlayerController* PC = Cast<APlayerController>(Passenger->GetController());
                if (PC) PC->Possess(Passenger);
            }
            Destroy();
            return;
        }
    }

    // Auto-deploy parachute at min height
    float HeightAboveGround = NewLocation.Z - GroundHeight;
    if (!bParachuteDeployed && HeightAboveGround < MinDeployHeight)
    {
        DeployParachute();
    }

    SetActorLocation(NewLocation);

    // Update passenger position
    if (Passenger)
    {
        Passenger->SetActorLocation(NewLocation);
    }
}

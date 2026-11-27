#include "VehicleBase.h"
#include "PUBGCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"

AVehicleBase::AVehicleBase()
{
    PrimaryActorTick.bCanEverTick = true;

    VehicleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleMesh"));
    RootComponent = VehicleMesh;
    VehicleMesh->SetSimulatePhysics(true);

    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(RootComponent);
    CameraArm->TargetArmLength = 400.f;
    CameraArm->bUsePawnControlRotation = true;

    VehicleCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleCamera"));
    VehicleCamera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
}

void AVehicleBase::BeginPlay()
{
    Super::BeginPlay();
}

void AVehicleBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    UpdatePhysics(DeltaTime);
    UpdateCamera(DeltaTime);
}

void AVehicleBase::EnterVehicle(APUBGCharacter* Character)
{
    if (Occupant || !Character) return;

    Occupant = Character;
    Character->DetachFromControllerPendingDestroy();
    Character->SetActorHiddenInGame(true);
    Character->SetActorEnableCollision(false);

    // Possess vehicle
    APlayerController* PC = Cast<APlayerController>(Character->GetController());
    if (PC)
    {
        PC->Possess(this);
    }
}

void AVehicleBase::ExitVehicle()
{
    if (!Occupant) return;

    // Spawn character next to vehicle
    FVector ExitLocation = GetActorLocation() + GetActorRightVector() * 200.f;
    Occupant->SetActorLocation(ExitLocation);
    Occupant->SetActorHiddenInGame(false);
    Occupant->SetActorEnableCollision(true);

    APlayerController* PC = Cast<APlayerController>(GetController());
    if (PC)
    {
        PC->Possess(Occupant);
    }

    Occupant = nullptr;
}

void AVehicleBase::ApplyThrottle(float Value)
{
    CurrentSpeed = FMath::Clamp(CurrentSpeed + Value * Acceleration, -MaxSpeed * 0.5f, MaxSpeed);
}

void AVehicleBase::ApplySteering(float Value)
{
    CurrentSteering = Value;
}

void AVehicleBase::ApplyBrake(bool bBrake)
{
    bBraking = bBrake;
}

void AVehicleBase::UpdatePhysics(float DeltaTime)
{
    if (bBraking)
    {
        CurrentSpeed = FMath::FInterpTo(CurrentSpeed, 0.f, DeltaTime, BrakeForce);
    }

    // Apply movement
    FVector Forward = GetActorForwardVector();
    FVector NewLocation = GetActorLocation() + Forward * CurrentSpeed * DeltaTime;
    SetActorLocation(NewLocation, true);

    // Apply steering
    if (FMath::Abs(CurrentSpeed) > 1.f)
    {
        FRotator NewRot = GetActorRotation();
        NewRot.Yaw += CurrentSteering * TurnRate * DeltaTime * (CurrentSpeed / MaxSpeed);
        SetActorRotation(NewRot);
    }

    // Friction
    CurrentSpeed *= 0.99f;
}

void AVehicleBase::UpdateCamera(float DeltaTime)
{
    // Camera follows vehicle
}

#include "WeaponGrenade.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

AWeaponGrenade::AWeaponGrenade()
{
    PrimaryActorTick.bCanEverTick = true;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;
    Mesh->SetSimulatePhysics(true);
}

void AWeaponGrenade::BeginPlay()
{
    Super::BeginPlay();
}

void AWeaponGrenade::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bThrown)
    {
        Timer += DeltaTime;
        if (Timer >= FuseTime)
        {
            Explode();
        }
    }
}

void AWeaponGrenade::Throw(FVector Direction, float Force)
{
    bThrown = true;
    Mesh->SetPhysicsLinearVelocity(Direction * Force);
}

void AWeaponGrenade::Explode()
{
    // Spawn explosion VFX
    // Apply damage in radius
    TArray<AActor*> Actors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APUBGCharacter::StaticClass(), Actors);

    for (AActor* Actor : Actors)
    {
        float Dist = FVector::Dist(GetActorLocation(), Actor->GetActorLocation());
        if (Dist <= ExplosionRadius)
        {
            if (UHealthComponent* Health = Actor->FindComponentByClass<UHealthComponent>())
            {
                float Damage = ExplosionDamage * (1.f - Dist / ExplosionRadius);
                Health->ApplyDamage(Damage, GetOwner(), false);
            }
        }
    }

    Destroy();
}

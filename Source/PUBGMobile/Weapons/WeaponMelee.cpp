#include "WeaponMelee.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SkeletalMeshComponent.h"

AWeaponMelee::AWeaponMelee()
{
    WeaponType = EWeaponType::Melee;
    Stats.Damage = 60.f;
    Stats.FireRate = 0.6f;
    Stats.Range = 200.f;
}

void AWeaponMelee::BeginPlay()
{
    Super::BeginPlay();
}

void AWeaponMelee::StartFire()
{
    // Melee attack (no ammo)
    ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
    if (!OwnerChar) return;

    FVector Start = OwnerChar->GetActorLocation();
    FVector End = Start + OwnerChar->GetActorForwardVector() * MeleeRange;

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);
    Params.AddIgnoredActor(GetOwner());

    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Pawn, Params))
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            if (UHealthComponent* Health = HitActor->FindComponentByClass<UHealthComponent>())
            {
                Health->ApplyDamage(MeleeDamage, GetOwner(), false);
            }
        }
    }

    // Play melee montage
    if (OwnerChar->GetMesh()->GetAnimInstance())
    {
        // Play melee animation
    }
}

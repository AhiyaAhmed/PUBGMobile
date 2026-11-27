#pragma once
#include "CoreMinimal.h"
#include "Weapon.h"
#include "WeaponMelee.generated.h"

UCLASS()
class PUBGMOBILE_API AWeaponMelee : public AWeapon
{
    GENERATED_BODY()
public:
    AWeaponMelee();
    virtual void StartFire() override;
protected:
    virtual void BeginPlay() override;
    UPROPERTY(EditDefaultsOnly) float MeleeRange = 200.f;
    UPROPERTY(EditDefaultsOnly) float MeleeDamage = 60.f;
};

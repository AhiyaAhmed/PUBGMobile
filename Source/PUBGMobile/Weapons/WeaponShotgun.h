#pragma once
#include "CoreMinimal.h"
#include "Weapon.h"
#include "WeaponShotgun.generated.h"

UCLASS()
class PUBGMOBILE_API AWeaponShotgun : public AWeapon
{
    GENERATED_BODY()
public:
    AWeaponShotgun();
protected:
    virtual void BeginPlay() override;
    virtual void FireShot() override;
    int32 PelletCount = 9;
    float PelletSpread = 5.f;
};

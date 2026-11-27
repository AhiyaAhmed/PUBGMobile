#pragma once
#include "CoreMinimal.h"
#include "Weapon.h"
#include "WeaponSniper.generated.h"

UCLASS()
class PUBGMOBILE_API AWeaponSniper : public AWeapon
{
    GENERATED_BODY()
public:
    AWeaponSniper();
    virtual void FireShot() override;
protected:
    virtual void BeginPlay() override;
    float ScopeFOV = 15.f;
};

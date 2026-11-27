#pragma once
#include "CoreMinimal.h"
#include "Weapon.h"
#include "WeaponSMG.generated.h"

UCLASS()
class PUBGMOBILE_API AWeaponSMG : public AWeapon
{
    GENERATED_BODY()
public:
    AWeaponSMG();
protected:
    virtual void BeginPlay() override;
};

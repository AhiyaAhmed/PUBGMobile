#pragma once
#include "CoreMinimal.h"
#include "VehicleBase.h"
#include "VehicleCar.generated.h"

UCLASS()
class PUBGMOBILE_API AVehicleCar : public AVehicleBase
{
    GENERATED_BODY()
public:
    AVehicleCar();
protected:
    virtual void BeginPlay() override;
};

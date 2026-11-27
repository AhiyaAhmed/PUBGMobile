#pragma once
#include "CoreMinimal.h"
#include "VehicleBase.h"
#include "VehicleBike.generated.h"

UCLASS()
class PUBGMOBILE_API AVehicleBike : public AVehicleBase
{
    GENERATED_BODY()
public:
    AVehicleBike();
protected:
    virtual void BeginPlay() override;
};

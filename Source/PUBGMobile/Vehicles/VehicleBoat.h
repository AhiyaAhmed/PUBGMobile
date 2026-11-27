#pragma once
#include "CoreMinimal.h"
#include "VehicleBase.h"
#include "VehicleBoat.generated.h"

UCLASS()
class PUBGMOBILE_API AVehicleBoat : public AVehicleBase
{
    GENERATED_BODY()
public:
    AVehicleBoat();
protected:
    virtual void BeginPlay() override;
    virtual void UpdatePhysics(float DeltaTime) override;
};

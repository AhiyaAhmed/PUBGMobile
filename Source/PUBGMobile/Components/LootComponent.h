#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LootComponent.generated.h"

USTRUCT(BlueprintType)
struct FLootItem
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ItemId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EItemType ItemType;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Quantity = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Weight = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) UTexture2D* Icon = nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) UStaticMesh* Mesh = nullptr;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLootChanged, FLootItem, Item);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PUBGMOBILE_API ULootComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    ULootComponent();

    UFUNCTION(BlueprintCallable) void AddLoot(FLootItem Item);
    UFUNCTION(BlueprintCallable) void RemoveLoot(FName ItemId, int32 Quantity);
    UFUNCTION(BlueprintCallable) bool HasLoot(FName ItemId) const;
    UFUNCTION(BlueprintCallable) FLootItem GetLootItem(FName ItemId) const;
    UFUNCTION(BlueprintCallable) TArray<FLootItem> GetAllLoot() const { return LootItems; }
    UFUNCTION(BlueprintCallable) void ClearLoot();

    UPROPERTY(BlueprintAssignable) FOnLootChanged OnLootAdded;
    UPROPERTY(BlueprintAssignable) FOnLootChanged OnLootRemoved;

protected:
    virtual void BeginPlay() override;

    UPROPERTY() TArray<FLootItem> LootItems;
};

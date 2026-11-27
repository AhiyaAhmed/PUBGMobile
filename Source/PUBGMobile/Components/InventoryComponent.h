#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

UENUM(BlueprintType)
enum class EItemType : uint8 { Weapon, Ammo, Armor, Helmet, Med, Boost, Throwable, Attachment, Backpack };

UENUM(BlueprintType)
enum class EAmmoType : uint8 { None, Bullets556, Bullets762, Bullets9mm, Bullets45, Bullets12Gauge, Bullets300 };

USTRUCT(BlueprintType)
struct FInventoryItem
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ItemId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EItemType ItemType;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Quantity = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 MaxStack = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Weight = 1.f;
};

USTRUCT(BlueprintType)
struct FWeaponSlot
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName WeaponId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EAmmoType AmmoType;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 CurrentAmmo = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 MaxAmmo = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FName> Attachments;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PUBGMOBILE_API UInventoryComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UInventoryComponent();

    // Capacity
    UFUNCTION(BlueprintCallable) bool AddItem(FInventoryItem Item);
    UFUNCTION(BlueprintCallable) bool RemoveItem(FName ItemId, int32 Quantity);
    UFUNCTION(BlueprintCallable) bool HasItem(FName ItemId) const;
    UFUNCTION(BlueprintCallable) int32 GetItemCount(FName ItemId) const;

    // Weapons
    UFUNCTION(BlueprintCallable) bool EquipWeapon(FName WeaponId, int32 SlotIndex);
    UFUNCTION(BlueprintCallable) bool SwapWeapon(int32 SlotIndex);
    UFUNCTION(BlueprintCallable) bool DropWeapon(int32 SlotIndex);
    UFUNCTION(BlueprintCallable) FWeaponSlot GetWeaponSlot(int32 Index) const;

    // Ammo
    UFUNCTION(BlueprintCallable) bool AddAmmo(EAmmoType AmmoType, int32 Amount);
    UFUNCTION(BlueprintCallable) int32 GetAmmoCount(EAmmoType AmmoType) const;
    UFUNCTION(BlueprintCallable) bool ConsumeAmmo(EAmmoType AmmoType, int32 Amount);

    // Armor
    UFUNCTION(BlueprintCallable) bool EquipArmor(FName ArmorId);
    UFUNCTION(BlueprintCallable) bool EquipHelmet(FName HelmetId);
    UFUNCTION(BlueprintCallable) bool EquipBackpack(FName BackpackId);

    // Weight
    UFUNCTION(BlueprintPure) float GetCurrentWeight() const;
    UFUNCTION(BlueprintPure) float GetMaxWeight() const;
    UFUNCTION(BlueprintPure) float GetWeightPercent() const;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory") int32 MaxWeaponSlots = 2;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory") float BaseMaxWeight = 150.f;

    UPROPERTY(BlueprintAssignable) FOnInventoryChanged OnInventoryChanged;

protected:
    virtual void BeginPlay() override;

    TArray<FInventoryItem> Items;
    TArray<FWeaponSlot> WeaponSlots;
    TMap<EAmmoType, int32> AmmoCounts;

    FName EquippedHelmet;
    FName EquippedVest;
    FName EquippedBackpack;

    float CurrentMaxWeight = 150.f;

    void UpdateMaxWeight();
};

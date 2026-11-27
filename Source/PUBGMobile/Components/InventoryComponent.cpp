#include "InventoryComponent.h"

UInventoryComponent::UInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    WeaponSlots.SetNum(2); // 2 weapon slots
}

void UInventoryComponent::BeginPlay()
{
    Super::BeginPlay();
    UpdateMaxWeight();
}

bool UInventoryComponent::AddItem(FInventoryItem Item)
{
    // Check weight
    if (GetCurrentWeight() + Item.Weight * Item.Quantity > CurrentMaxWeight)
        return false;

    // Check if stackable
    for (FInventoryItem& Existing : Items)
    {
        if (Existing.ItemId == Item.ItemId && Existing.Quantity < Existing.MaxStack)
        {
            int32 CanAdd = FMath::Min(Item.Quantity, Existing.MaxStack - Existing.Quantity);
            Existing.Quantity += CanAdd;
            Item.Quantity -= CanAdd;
            if (Item.Quantity <= 0)
            {
                OnInventoryChanged.Broadcast();
                return true;
            }
        }
    }

    // Add new item
    if (Item.Quantity > 0)
    {
        Items.Add(Item);
        OnInventoryChanged.Broadcast();
        return true;
    }
    return false;
}

bool UInventoryComponent::RemoveItem(FName ItemId, int32 Quantity)
{
    for (int32 i = 0; i < Items.Num(); i++)
    {
        if (Items[i].ItemId == ItemId)
        {
            Items[i].Quantity -= Quantity;
            if (Items[i].Quantity <= 0)
                Items.RemoveAt(i);
            OnInventoryChanged.Broadcast();
            return true;
        }
    }
    return false;
}

bool UInventoryComponent::HasItem(FName ItemId) const
{
    for (const FInventoryItem& Item : Items)
        if (Item.ItemId == ItemId) return true;
    return false;
}

int32 UInventoryComponent::GetItemCount(FName ItemId) const
{
    for (const FInventoryItem& Item : Items)
        if (Item.ItemId == ItemId) return Item.Quantity;
    return 0;
}

bool UInventoryComponent::EquipWeapon(FName WeaponId, int32 SlotIndex)
{
    if (SlotIndex < 0 || SlotIndex >= WeaponSlots.Num()) return false;
    WeaponSlots[SlotIndex].WeaponId = WeaponId;
    OnInventoryChanged.Broadcast();
    return true;
}

bool UInventoryComponent::SwapWeapon(int32 SlotIndex)
{
    // Swap between weapon slots
    if (WeaponSlots.Num() < 2) return false;
    // Implementation depends on current equipped weapon
    return true;
}

bool UInventoryComponent::DropWeapon(int32 SlotIndex)
{
    if (SlotIndex < 0 || SlotIndex >= WeaponSlots.Num()) return false;
    WeaponSlots[SlotIndex] = FWeaponSlot();
    OnInventoryChanged.Broadcast();
    return true;
}

FWeaponSlot UInventoryComponent::GetWeaponSlot(int32 Index) const
{
    if (Index >= 0 && Index < WeaponSlots.Num())
        return WeaponSlots[Index];
    return FWeaponSlot();
}

bool UInventoryComponent::AddAmmo(EAmmoType AmmoType, int32 Amount)
{
    if (AmmoCounts.Contains(AmmoType))
        AmmoCounts[AmmoType] += Amount;
    else
        AmmoCounts.Add(AmmoType, Amount);
    OnInventoryChanged.Broadcast();
    return true;
}

int32 UInventoryComponent::GetAmmoCount(EAmmoType AmmoType) const
{
    if (const int32* Count = AmmoCounts.Find(AmmoType))
        return *Count;
    return 0;
}

bool UInventoryComponent::ConsumeAmmo(EAmmoType AmmoType, int32 Amount)
{
    if (int32* Count = AmmoCounts.Find(AmmoType))
    {
        if (*Count >= Amount)
        {
            *Count -= Amount;
            OnInventoryChanged.Broadcast();
            return true;
        }
    }
    return false;
}

bool UInventoryComponent::EquipArmor(FName ArmorId)
{
    EquippedVest = ArmorId;
    // Update health component armor level
    OnInventoryChanged.Broadcast();
    return true;
}

bool UInventoryComponent::EquipHelmet(FName HelmetId)
{
    EquippedHelmet = HelmetId;
    OnInventoryChanged.Broadcast();
    return true;
}

bool UInventoryComponent::EquipBackpack(FName BackpackId)
{
    EquippedBackpack = BackpackId;
    UpdateMaxWeight();
    OnInventoryChanged.Broadcast();
    return true;
}

float UInventoryComponent::GetCurrentWeight() const
{
    float Weight = 0.f;
    for (const FInventoryItem& Item : Items)
        Weight += Item.Weight * Item.Quantity;
    return Weight;
}

float UInventoryComponent::GetMaxWeight() const { return CurrentMaxWeight; }
float UInventoryComponent::GetWeightPercent() const { return CurrentMaxWeight > 0 ? GetCurrentWeight() / CurrentMaxWeight : 0.f; }

void UInventoryComponent::UpdateMaxWeight()
{
    // Backpack increases max weight
    float BackpackBonus = 0.f;
    if (EquippedBackpack == "Backpack_L1") BackpackBonus = 50.f;
    else if (EquippedBackpack == "Backpack_L2") BackpackBonus = 100.f;
    else if (EquippedBackpack == "Backpack_L3") BackpackBonus = 150.f;
    CurrentMaxWeight = BaseMaxWeight + BackpackBonus;
}

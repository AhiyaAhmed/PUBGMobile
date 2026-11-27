#include "LootComponent.h"

ULootComponent::ULootComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void ULootComponent::BeginPlay()
{
    Super::BeginPlay();
}

void ULootComponent::AddLoot(FLootItem Item)
{
    // Check if stackable
    for (FLootItem& Existing : LootItems)
    {
        if (Existing.ItemId == Item.ItemId)
        {
            Existing.Quantity += Item.Quantity;
            OnLootAdded.Broadcast(Item);
            return;
        }
    }
    LootItems.Add(Item);
    OnLootAdded.Broadcast(Item);
}

void ULootComponent::RemoveLoot(FName ItemId, int32 Quantity)
{
    for (int32 i = 0; i < LootItems.Num(); i++)
    {
        if (LootItems[i].ItemId == ItemId)
        {
            LootItems[i].Quantity -= Quantity;
            if (LootItems[i].Quantity <= 0)
            {
                FLootItem Removed = LootItems[i];
                LootItems.RemoveAt(i);
                OnLootRemoved.Broadcast(Removed);
            }
            else
            {
                FLootItem Updated = LootItems[i];
                OnLootRemoved.Broadcast(Updated);
            }
            return;
        }
    }
}

bool ULootComponent::HasLoot(FName ItemId) const
{
    for (const FLootItem& Item : LootItems)
    {
        if (Item.ItemId == ItemId) return true;
    }
    return false;
}

FLootItem ULootComponent::GetLootItem(FName ItemId) const
{
    for (const FLootItem& Item : LootItems)
    {
        if (Item.ItemId == ItemId) return Item;
    }
    return FLootItem();
}

void ULootComponent::ClearLoot()
{
    LootItems.Empty();
}

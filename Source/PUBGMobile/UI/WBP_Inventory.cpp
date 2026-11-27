#include "WBP_Inventory.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/UniformGridPanel.h"
#include "PUBGPlayerController.h"
#include "InventoryComponent.h"
#include "PUBGCharacter.h"

void UWBP_Inventory::NativeConstruct()
{
    Super::NativeConstruct();

    if (UseButton) UseButton->OnClicked.AddDynamic(this, &UWBP_Inventory::OnUseItem);
    if (EquipButton) EquipButton->OnClicked.AddDynamic(this, &UWBP_Inventory::OnEquipItem);
    if (DropButton) DropButton->OnClicked.AddDynamic(this, &UWBP_Inventory::OnDropItem);
    if (CloseButton) CloseButton->OnClicked.AddDynamic(this, &UWBP_Inventory::OnCloseInventory);

    RefreshInventory();
}

void UWBP_Inventory::RefreshInventory()
{
    // Refresh item grid from inventory component
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        if (APUBGCharacter* C = Cast<APUBGCharacter>(PC->GetPawn()))
        {
            if (UInventoryComponent* Inv = C->InventoryComp)
            {
                // Update weight
                if (WeightBar) WeightBar->SetPercent(Inv->GetWeightPercent());
                if (WeightText)
                {
                    WeightText->SetText(FText::FromString(FString::Printf(TEXT("%.1f / %.1f kg"), Inv->GetCurrentWeight(), Inv->GetMaxWeight())));
                }
            }
        }
    }
}

void UWBP_Inventory::OnItemSelected(int32 Index)
{
    SelectedIndex = Index;
    // Update item details panel
}

void UWBP_Inventory::OnUseItem()
{
    // Use selected item
}

void UWBP_Inventory::OnEquipItem()
{
    // Equip selected weapon/armor
}

void UWBP_Inventory::OnDropItem()
{
    // Drop selected item
}

void UWBP_Inventory::OnCloseInventory()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->HideInventory();
    }
}

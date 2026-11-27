#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WBP_Inventory.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UProgressBar;
class UUniformGridPanel;

UCLASS()
class PUBGMOBILE_API UWBP_Inventory : public UUserWidget
{
    GENERATED_BODY()
public:
    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintCallable) void RefreshInventory();
    UFUNCTION(BlueprintCallable) void OnItemSelected(int32 Index);
    UFUNCTION(BlueprintCallable) void OnUseItem();
    UFUNCTION(BlueprintCallable) void OnEquipItem();
    UFUNCTION(BlueprintCallable) void OnDropItem();
    UFUNCTION(BlueprintCallable) void OnCloseInventory();

protected:
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UUniformGridPanel* ItemGrid;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UImage* ItemIcon;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* ItemName;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* ItemDescription;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* ItemWeight;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* ItemQuantity;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UProgressBar* WeightBar;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UTextBlock* WeightText;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UButton* UseButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UButton* EquipButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UButton* DropButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UButton* CloseButton;

    UPROPERTY() int32 SelectedIndex = -1;
};

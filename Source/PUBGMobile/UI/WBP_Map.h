#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WBP_Map.generated.h"

class UImage;
class UButton;
class UCanvasPanel;

UCLASS()
class PUBGMOBILE_API UWBP_Map : public UUserWidget
{
    GENERATED_BODY()
public:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    UFUNCTION(BlueprintCallable) void UpdatePlayerPosition(FVector Location);
    UFUNCTION(BlueprintCallable) void UpdateZoneCircle(FVector Center, float Radius);
    UFUNCTION(BlueprintCallable) void AddTeammateMarker(FVector Location);
    UFUNCTION(BlueprintCallable) void AddEnemyMarker(FVector Location);
    UFUNCTION(BlueprintCallable) void AddLootMarker(FVector Location);
    UFUNCTION(BlueprintCallable) void OnCloseMap();

protected:
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UImage* MapImage;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UImage* ZoneCircle;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UImage* PlayerMarker;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UCanvasPanel* MarkerCanvas;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) UButton* CloseButton;

    FVector2D MapSize = FVector2D(1024.f, 1024.f);
    float WorldSize = 800000.f; // 8x8 km in cm

    FVector2D WorldToMap(FVector WorldLocation) const;
};

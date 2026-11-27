#include "WBP_Map.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "PUBGPlayerController.h"

void UWBP_Map::NativeConstruct()
{
    Super::NativeConstruct();
    if (CloseButton) CloseButton->OnClicked.AddDynamic(this, &UWBP_Map::OnCloseMap);
}

void UWBP_Map::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
}

void UWBP_Map::UpdatePlayerPosition(FVector Location)
{
    if (PlayerMarker)
    {
        // Convert world location to map position
        FVector2D MapPos = WorldToMap(Location);
        PlayerMarker->SetRenderTranslation(MapPos);
    }
}

void UWBP_Map::UpdateZoneCircle(FVector Center, float Radius)
{
    if (ZoneCircle)
    {
        FVector2D MapCenter = WorldToMap(Center);
        ZoneCircle->SetRenderTranslation(MapCenter);
        // Scale circle based on radius
        float Scale = (Radius / WorldSize) * MapSize.X;
        ZoneCircle->SetRenderScale(FVector2D(Scale, Scale));
    }
}

void UWBP_Map::AddTeammateMarker(FVector Location)
{
    // Add teammate marker to canvas
}

void UWBP_Map::AddEnemyMarker(FVector Location)
{
    // Add enemy marker to canvas
}

void UWBP_Map::AddLootMarker(FVector Location)
{
    // Add loot marker to canvas
}

void UWBP_Map::OnCloseMap()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->HideMap();
    }
}

FVector2D UWBP_Map::WorldToMap(FVector WorldLocation) const
{
    float X = (WorldLocation.X / WorldSize + 0.5f) * MapSize.X;
    float Y = (WorldLocation.Y / WorldSize + 0.5f) * MapSize.Y;
    return FVector2D(X, Y);
}

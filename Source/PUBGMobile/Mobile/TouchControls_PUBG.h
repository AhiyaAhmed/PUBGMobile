#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TouchControls_PUBG.generated.h"

UCLASS()
class PUBGMOBILE_API UTouchControls_PUBG : public UUserWidget
{
    GENERATED_BODY()
public:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    // Touch handlers
    UFUNCTION() void OnJoystickTouchStarted(ETouchIndex::Type FingerIndex, FVector Location);
    UFUNCTION() void OnJoystickTouchMoved(ETouchIndex::Type FingerIndex, FVector Location);
    UFUNCTION() void OnJoystickTouchEnded(ETouchIndex::Type FingerIndex, FVector Location);

    UFUNCTION() void OnLookTouchStarted(ETouchIndex::Type FingerIndex, FVector Location);
    UFUNCTION() void OnLookTouchMoved(ETouchIndex::Type FingerIndex, FVector Location);
    UFUNCTION() void OnLookTouchEnded(ETouchIndex::Type FingerIndex, FVector Location);

    UFUNCTION() void OnFirePressed();
    UFUNCTION() void OnFireReleased();
    UFUNCTION() void OnAimPressed();
    UFUNCTION() void OnAimReleased();
    UFUNCTION() void OnReloadPressed();
    UFUNCTION() void OnJumpPressed();
    UFUNCTION() void OnCrouchPressed();
    UFUNCTION() void OnPronePressed();
    UFUNCTION() void OnInteractPressed();
    UFUNCTION() void OnMapPressed();
    UFUNCTION() void OnInventoryPressed();
    UFUNCTION() void OnSettingsPressed();

    // Joystick output
    UFUNCTION(BlueprintPure) FVector2D GetJoystickInput() const { return JoystickInput; }
    UFUNCTION(BlueprintPure) FVector2D GetLookInput() const { return LookInput; }

protected:
    // Widget references (bind in Blueprint)
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UImage* JoystickBase;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UImage* JoystickThumb;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* FireButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* AimButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* ReloadButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* JumpButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* CrouchButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* ProneButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* InteractButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* MapButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* InventoryButton;
    UPROPERTY(BlueprintReadWrite, meta=(BindWidget)) class UButton* SettingsButton;

    FVector2D JoystickInput = FVector2D::ZeroVector;
    FVector2D LookInput = FVector2D::ZeroVector;

    FVector2D JoystickCenter = FVector2D::ZeroVector;
    float JoystickRadius = 80.f;
    bool bJoystickActive = false;
    ETouchIndex::Type JoystickFinger = ETouchIndex::Touch1;

    FVector2D LookStart = FVector2D::ZeroVector;
    bool bLookActive = false;
    ETouchIndex::Type LookFinger = ETouchIndex::Touch2;
};

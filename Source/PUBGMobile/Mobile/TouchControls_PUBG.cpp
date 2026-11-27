#include "TouchControls_PUBG.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "PUBGPlayerController.h"

void UTouchControls_PUBG::NativeConstruct()
{
    Super::NativeConstruct();

    // Bind button events
    if (FireButton)
    {
        FireButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnFirePressed);
        FireButton->OnReleased.AddDynamic(this, &UTouchControls_PUBG::OnFireReleased);
    }
    if (AimButton)
    {
        AimButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnAimPressed);
        AimButton->OnReleased.AddDynamic(this, &UTouchControls_PUBG::OnAimReleased);
    }
    if (ReloadButton) ReloadButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnReloadPressed);
    if (JumpButton) JumpButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnJumpPressed);
    if (CrouchButton) CrouchButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnCrouchPressed);
    if (ProneButton) ProneButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnPronePressed);
    if (InteractButton) InteractButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnInteractPressed);
    if (MapButton) MapButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnMapPressed);
    if (InventoryButton) InventoryButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnInventoryPressed);
    if (SettingsButton) SettingsButton->OnPressed.AddDynamic(this, &UTouchControls_PUBG::OnSettingsPressed);

    // Store joystick center
    if (JoystickBase)
    {
        JoystickCenter = JoystickBase->GetCachedGeometry().GetLocalSize() / 2.f;
    }
}

void UTouchControls_PUBG::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    // Update joystick thumb position
    if (JoystickThumb && bJoystickActive)
    {
        FVector2D ThumbPos = JoystickCenter + JoystickInput * JoystickRadius;
        JoystickThumb->SetRenderTranslation(ThumbPos - JoystickCenter);
    }
}

void UTouchControls_PUBG::OnJoystickTouchStarted(ETouchIndex::Type FingerIndex, FVector Location)
{
    bJoystickActive = true;
    JoystickFinger = FingerIndex;
    JoystickCenter = FVector2D(Location.X, Location.Y);
}

void UTouchControls_PUBG::OnJoystickTouchMoved(ETouchIndex::Type FingerIndex, FVector Location)
{
    if (!bJoystickActive || FingerIndex != JoystickFinger) return;

    FVector2D CurrentPos(Location.X, Location.Y);
    FVector2D Delta = CurrentPos - JoystickCenter;
    float Distance = Delta.Size();

    if (Distance > JoystickRadius)
    {
        Delta = Delta.GetSafeNormal() * JoystickRadius;
    }

    JoystickInput = Delta / JoystickRadius;
}

void UTouchControls_PUBG::OnJoystickTouchEnded(ETouchIndex::Type FingerIndex, FVector Location)
{
    if (FingerIndex != JoystickFinger) return;
    bJoystickActive = false;
    JoystickInput = FVector2D::ZeroVector;
}

void UTouchControls_PUBG::OnLookTouchStarted(ETouchIndex::Type FingerIndex, FVector Location)
{
    bLookActive = true;
    LookFinger = FingerIndex;
    LookStart = FVector2D(Location.X, Location.Y);
}

void UTouchControls_PUBG::OnLookTouchMoved(ETouchIndex::Type FingerIndex, FVector Location)
{
    if (!bLookActive || FingerIndex != LookFinger) return;

    FVector2D CurrentPos(Location.X, Location.Y);
    FVector2D Delta = CurrentPos - LookStart;
    LookInput = Delta * 0.01f; // Sensitivity
    LookStart = CurrentPos;
}

void UTouchControls_PUBG::OnLookTouchEnded(ETouchIndex::Type FingerIndex, FVector Location)
{
    if (FingerIndex != LookFinger) return;
    bLookActive = false;
    LookInput = FVector2D::ZeroVector;
}

void UTouchControls_PUBG::OnFirePressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchFire(true);
    }
}

void UTouchControls_PUBG::OnFireReleased()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchFire(false);
    }
}

void UTouchControls_PUBG::OnAimPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchAim(true);
    }
}

void UTouchControls_PUBG::OnAimReleased()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchAim(false);
    }
}

void UTouchControls_PUBG::OnReloadPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchReload();
    }
}

void UTouchControls_PUBG::OnJumpPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchJump();
    }
}

void UTouchControls_PUBG::OnCrouchPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchCrouch();
    }
}

void UTouchControls_PUBG::OnPronePressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchProne();
    }
}

void UTouchControls_PUBG::OnInteractPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchInteract();
    }
}

void UTouchControls_PUBG::OnMapPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchMap();
    }
}

void UTouchControls_PUBG::OnInventoryPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchInventory();
    }
}

void UTouchControls_PUBG::OnSettingsPressed()
{
    if (APUBGPlayerController* PC = Cast<APUBGPlayerController>(GetOwningPlayer()))
    {
        PC->OnTouchSettings();
    }
}

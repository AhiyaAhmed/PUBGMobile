#include "PUBGPlayerController.h"
#include "PUBGCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

APUBGPlayerController::APUBGPlayerController()
{
    bShowMouseCursor = false;
    bEnableClickEvents = false;
    bEnableMouseOverEvents = false;
}

void APUBGPlayerController::BeginPlay()
{
    Super::BeginPlay();

    FInputModeGameOnly InputMode;
    InputMode.SetConsumeCaptureMouseDown(true);
    SetInputMode(InputMode);

    // Create UI widgets
    if (HUDWidgetClass)
    {
        HUDWidget = CreateWidget<UUserWidget>(this, HUDWidgetClass);
        if (HUDWidget) HUDWidget->AddToViewport(0);
    }

#if PLATFORM_ANDROID || PLATFORM_IOS
    if (TouchControlsClass)
    {
        TouchControlsWidget = CreateWidget<UUserWidget>(this, TouchControlsClass);
        if (TouchControlsWidget) TouchControlsWidget->AddToViewport(1);
    }
#endif

    // Auto-pickup timer
    if (bAutoPickup)
    {
        GetWorldTimerManager().SetTimer(AutoPickupTimer, this, &APUBGPlayerController::AutoPickupTick, 0.5f, true);
    }
}

void APUBGPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
    {
        if (MoveAction) EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APUBGPlayerController::HandleTouchMove);
        if (LookAction) EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &APUBGPlayerController::HandleTouchLook);
        if (FireAction)
        {
            EIC->BindAction(FireAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchFire);
            EIC->BindAction(FireAction, ETriggerEvent::Completed, this, &APUBGPlayerController::HandleTouchFire);
        }
        if (AimAction)
        {
            EIC->BindAction(AimAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchAim);
            EIC->BindAction(AimAction, ETriggerEvent::Completed, this, &APUBGPlayerController::HandleTouchAim);
        }
        if (ReloadAction) EIC->BindAction(ReloadAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchReload);
        if (JumpAction) EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchJump);
        if (CrouchAction) EIC->BindAction(CrouchAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchCrouch);
        if (ProneAction) EIC->BindAction(ProneAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchProne);
        if (InteractAction) EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchInteract);
        if (MapAction) EIC->BindAction(MapAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchMap);
        if (InventoryAction) EIC->BindAction(InventoryAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchInventory);
        if (SettingsAction) EIC->BindAction(SettingsAction, ETriggerEvent::Started, this, &APUBGPlayerController::HandleTouchSettings);
    }
}

void APUBGPlayerController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void APUBGPlayerController::HandleTouchMove(const FInputActionValue& Value)
{
    FVector2D V = Value.Get<FVector2D>();
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
    {
        const FRotator Yaw(0, GetControlRotation().Yaw, 0);
        const FVector F = FRotationMatrix(Yaw).GetUnitAxis(EAxis::X);
        const FVector R = FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y);
        C->AddMovementInput(F, V.Y);
        C->AddMovementInput(R, V.X);
    }
}

void APUBGPlayerController::HandleTouchLook(const FInputActionValue& Value)
{
    FVector2D V = Value.Get<FVector2D>();
    AddYawInput(V.X * 0.5f);
    AddPitchInput(V.Y * 0.5f);
}

void APUBGPlayerController::HandleTouchFire(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
    {
        if (bPressed)
        {
            if (bAutoFire)
            {
                GetWorldTimerManager().SetTimer(AutoFireTimer, this, &APUBGPlayerController::AutoFireTick, AutoFireDelay, true);
            }
            else
            {
                C->StartFire();
            }
        }
        else
        {
            GetWorldTimerManager().ClearTimer(AutoFireTimer);
            C->StopFire();
        }
    }
}

void APUBGPlayerController::HandleTouchAim(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
    {
        if (bPressed) C->StartAim();
        else C->StopAim();
    }
}

void APUBGPlayerController::HandleTouchReload(const FInputActionValue& Value)
{
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
        C->Reload();
}

void APUBGPlayerController::HandleTouchJump(const FInputActionValue& Value)
{
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
        C->Jump();
}

void APUBGPlayerController::HandleTouchCrouch(const FInputActionValue& Value)
{
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
        C->ToggleCrouch();
}

void APUBGPlayerController::HandleTouchProne(const FInputActionValue& Value)
{
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
        C->ToggleProne();
}

void APUBGPlayerController::HandleTouchInteract(const FInputActionValue& Value)
{
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
        C->Interact();
}

void APUBGPlayerController::HandleTouchMap(const FInputActionValue& Value)
{
    ShowMap();
}

void APUBGPlayerController::HandleTouchInventory(const FInputActionValue& Value)
{
    ShowInventory();
}

void APUBGPlayerController::HandleTouchSettings(const FInputActionValue& Value)
{
    ShowSettings();
}

void APUBGPlayerController::AutoFireTick()
{
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
    {
        C->Fire();
    }
}

void APUBGPlayerController::AutoPickupTick()
{
    // Auto-pickup nearby items
    if (APUBGCharacter* C = Cast<APUBGCharacter>(GetPawn()))
    {
        // Check for nearby loot and auto-pickup
    }
}

void APUBGPlayerController::EnableGyroscope(bool bEnable)
{
    bGyroEnabled = bEnable;
#if PLATFORM_ANDROID || PLATFORM_IOS
    if (bEnable)
    {
        // Enable motion input via platform API
    }
#endif
}

void APUBGPlayerController::SetGyroSensitivity(float Sensitivity)
{
    GyroSensitivity = FMath::Clamp(Sensitivity, 0.1f, 3.f);
}

void APUBGPlayerController::ShowHUD()
{
    if (HUDWidget) HUDWidget->SetVisibility(ESlateVisibility::Visible);
}

void APUBGPlayerController::HideHUD()
{
    if (HUDWidget) HUDWidget->SetVisibility(ESlateVisibility::Hidden);
}

void APUBGPlayerController::ShowInventory()
{
    if (!InventoryWidget && InventoryWidgetClass)
    {
        InventoryWidget = CreateWidget<UUserWidget>(this, InventoryWidgetClass);
    }
    if (InventoryWidget)
    {
        InventoryWidget->AddToViewport(10);
        SetInputMode(FInputModeUIOnly());
        bShowMouseCursor = true;
    }
}

void APUBGPlayerController::HideInventory()
{
    if (InventoryWidget)
    {
        InventoryWidget->RemoveFromParent();
        FInputModeGameOnly InputMode;
        SetInputMode(InputMode);
        bShowMouseCursor = false;
    }
}

void APUBGPlayerController::ShowMap()
{
    if (!MapWidget && MapWidgetClass)
    {
        MapWidget = CreateWidget<UUserWidget>(this, MapWidgetClass);
    }
    if (MapWidget)
    {
        MapWidget->AddToViewport(10);
        SetInputMode(FInputModeUIOnly());
        bShowMouseCursor = true;
    }
}

void APUBGPlayerController::HideMap()
{
    if (MapWidget)
    {
        MapWidget->RemoveFromParent();
        FInputModeGameOnly InputMode;
        SetInputMode(InputMode);
        bShowMouseCursor = false;
    }
}

void APUBGPlayerController::ShowSettings()
{
    if (!SettingsWidget && SettingsWidgetClass)
    {
        SettingsWidget = CreateWidget<UUserWidget>(this, SettingsWidgetClass);
    }
    if (SettingsWidget)
    {
        SettingsWidget->AddToViewport(10);
        SetInputMode(FInputModeUIOnly());
        bShowMouseCursor = true;
    }
}

void APUBGPlayerController::HideSettings()
{
    if (SettingsWidget)
    {
        SettingsWidget->RemoveFromParent();
        FInputModeGameOnly InputMode;
        SetInputMode(InputMode);
        bShowMouseCursor = false;
    }
}

void APUBGPlayerController::ShowResults()
{
    if (!ResultsWidget && ResultsWidgetClass)
    {
        ResultsWidget = CreateWidget<UUserWidget>(this, ResultsWidgetClass);
    }
    if (ResultsWidget)
    {
        ResultsWidget->AddToViewport(100);
    }
}

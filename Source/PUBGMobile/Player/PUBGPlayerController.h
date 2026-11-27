#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PUBGPlayerController.generated.h"

class UUserWidget;
class APUBGCharacter;

UCLASS()
class PUBGMOBILE_API APUBGPlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    APUBGPlayerController();

    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void Tick(float DeltaTime) override;

    // Touch controls
    UFUNCTION(BlueprintCallable) void OnTouchMove(const FVector2D& Delta);
    UFUNCTION(BlueprintCallable) void OnTouchLook(const FVector2D& Delta);
    UFUNCTION(BlueprintCallable) void OnTouchFire(bool bPressed);
    UFUNCTION(BlueprintCallable) void OnTouchAim(bool bPressed);
    UFUNCTION(BlueprintCallable) void OnTouchReload();
    UFUNCTION(BlueprintCallable) void OnTouchJump();
    UFUNCTION(BlueprintCallable) void OnTouchCrouch();
    UFUNCTION(BlueprintCallable) void OnTouchProne();
    UFUNCTION(BlueprintCallable) void OnTouchInteract();
    UFUNCTION(BlueprintCallable) void OnTouchMap();
    UFUNCTION(BlueprintCallable) void OnTouchInventory();
    UFUNCTION(BlueprintCallable) void OnTouchSettings();

    // Mobile settings
    UFUNCTION(BlueprintCallable) void EnableGyroscope(bool bEnable);
    UFUNCTION(BlueprintCallable) void SetGyroSensitivity(float Sensitivity);

    // UI
    UFUNCTION(BlueprintCallable) void ShowHUD();
    UFUNCTION(BlueprintCallable) void HideHUD();
    UFUNCTION(BlueprintCallable) void ShowInventory();
    UFUNCTION(BlueprintCallable) void HideInventory();
    UFUNCTION(BlueprintCallable) void ShowMap();
    UFUNCTION(BlueprintCallable) void HideMap();
    UFUNCTION(BlueprintCallable) void ShowSettings();
    UFUNCTION(BlueprintCallable) void HideSettings();
    UFUNCTION(BlueprintCallable) void ShowResults();

    // Auto features
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mobile") bool bAutoFire = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mobile") float AutoFireDelay = 0.1f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mobile") bool bAutoPickup = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mobile") bool bGyroEnabled = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mobile") float GyroSensitivity = 1.f;

    // UI Widget classes
    UPROPERTY(EditDefaultsOnly, Category="UI") TSubclassOf<UUserWidget> HUDWidgetClass;
    UPROPERTY(EditDefaultsOnly, Category="UI") TSubclassOf<UUserWidget> TouchControlsClass;
    UPROPERTY(EditDefaultsOnly, Category="UI") TSubclassOf<UUserWidget> InventoryWidgetClass;
    UPROPERTY(EditDefaultsOnly, Category="UI") TSubclassOf<UUserWidget> MapWidgetClass;
    UPROPERTY(EditDefaultsOnly, Category="UI") TSubclassOf<UUserWidget> SettingsWidgetClass;
    UPROPERTY(EditDefaultsOnly, Category="UI") TSubclassOf<UUserWidget> ResultsWidgetClass;

protected:
    void HandleTouchMove(const FInputActionValue& Value);
    void HandleTouchLook(const FInputActionValue& Value);
    void HandleTouchFire(const FInputActionValue& Value);
    void HandleTouchAim(const FInputActionValue& Value);
    void HandleTouchReload(const FInputActionValue& Value);
    void HandleTouchJump(const FInputActionValue& Value);
    void HandleTouchCrouch(const FInputActionValue& Value);
    void HandleTouchProne(const FInputActionValue& Value);
    void HandleTouchInteract(const FInputActionValue& Value);
    void HandleTouchMap(const FInputActionValue& Value);
    void HandleTouchInventory(const FInputActionValue& Value);
    void HandleTouchSettings(const FInputActionValue& Value);

    void AutoFireTick();
    void AutoPickupTick();

    UPROPERTY() UUserWidget* HUDWidget = nullptr;
    UPROPERTY() UUserWidget* TouchControlsWidget = nullptr;
    UPROPERTY() UUserWidget* InventoryWidget = nullptr;
    UPROPERTY() UUserWidget* MapWidget = nullptr;
    UPROPERTY() UUserWidget* SettingsWidget = nullptr;
    UPROPERTY() UUserWidget* ResultsWidget = nullptr;

    FTimerHandle AutoFireTimer;
    FTimerHandle AutoPickupTimer;

    // Input actions
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* MoveAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* LookAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* FireAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* AimAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* ReloadAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* JumpAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* CrouchAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* ProneAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* InteractAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* MapAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* InventoryAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* SettingsAction;
};

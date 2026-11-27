#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PUBGCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UHealthComponent;
class UInventoryComponent;
class AWeapon;

UENUM(BlueprintType)
enum class EStance : uint8 { Stand, Crouch, Prone };

UENUM(BlueprintType)
enum class EPeekState : uint8 { None, Left, Right };

UCLASS()
class PUBGMOBILE_API APUBGCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    APUBGCharacter();

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    // Movement
    UFUNCTION(BlueprintCallable) void SetStance(EStance NewStance);
    UFUNCTION(BlueprintCallable) void ToggleCrouch();
    UFUNCTION(BlueprintCallable) void ToggleProne();
    UFUNCTION(BlueprintCallable) void StartSprint();
    UFUNCTION(BlueprintCallable) void StopSprint();
    UFUNCTION(BlueprintCallable) void StartJump();
    UFUNCTION(BlueprintCallable) void StartSwim();
    UFUNCTION(BlueprintCallable) void StopSwim();

    // Combat
    UFUNCTION(BlueprintCallable) void StartFire();
    UFUNCTION(BlueprintCallable) void StopFire();
    UFUNCTION(BlueprintCallable) void Fire();  // Single shot for auto-fire tick
    UFUNCTION(BlueprintCallable) void Reload();
    UFUNCTION(BlueprintCallable) void SwitchWeapon();
    UFUNCTION(BlueprintCallable) void StartAim();
    UFUNCTION(BlueprintCallable) void StopAim();
    UFUNCTION(BlueprintCallable) void StartPeekLeft();
    UFUNCTION(BlueprintCallable) void StopPeekLeft();
    UFUNCTION(BlueprintCallable) void StartPeekRight();
    UFUNCTION(BlueprintCallable) void StopPeekRight();
    UFUNCTION(BlueprintCallable) void ThrowGrenade();

    // Interaction
    UFUNCTION(BlueprintCallable) void Interact();
    UFUNCTION(BlueprintCallable) void PickupItem(AActor* Item);
    UFUNCTION(BlueprintCallable) void DropItem(FName ItemId);

    // Getters
    UFUNCTION(BlueprintPure) EStance GetStance() const { return CurrentStance; }
    UFUNCTION(BlueprintPure) bool IsAiming() const { return bAiming; }
    UFUNCTION(BlueprintPure) bool IsSprinting() const { return bSprinting; }
    UFUNCTION(BlueprintPure) bool IsSwimming() const { return bSwimming; }
    UFUNCTION(BlueprintPure) AWeapon* GetEquippedWeapon() const { return EquippedWeapon; }

    // Components
    UPROPERTY(VisibleAnywhere, Category="Camera") USpringArmComponent* SpringArm;
    UPROPERTY(VisibleAnywhere, Category="Camera") UCameraComponent* FollowCamera;
    UPROPERTY(VisibleAnywhere, Category="Health") UHealthComponent* HealthComp;
    UPROPERTY(VisibleAnywhere, Category="Inventory") UInventoryComponent* InventoryComp;

    // Input
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputMappingContext* DefaultMappingContext;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* MoveAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* LookAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* FireAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* AimAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* ReloadAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* JumpAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* CrouchAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* ProneAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* SprintAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* InteractAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* SwitchWeaponAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* PeekLeftAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* PeekRightAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") class UInputAction* ThrowAction;

    // Weapon
    UPROPERTY(EditDefaultsOnly, Category="Weapon") TSubclassOf<AWeapon> DefaultWeaponClass;

protected:
    void Move(const struct FInputActionValue& Value);
    void Look(const struct FInputActionValue& Value);
    void HandleFire(const struct FInputActionValue& Value);
    void HandleAim(const struct FInputActionValue& Value);
    void HandleReload(const struct FInputActionValue& Value);
    void HandleJump(const struct FInputActionValue& Value);
    void HandleCrouch(const struct FInputActionValue& Value);
    void HandleProne(const struct FInputActionValue& Value);
    void HandleSprint(const struct FInputActionValue& Value);
    void HandleInteract(const struct FInputActionValue& Value);
    void HandleSwitchWeapon(const struct FInputActionValue& Value);
    void HandlePeekLeft(const struct FInputActionValue& Value);
    void HandlePeekRight(const struct FInputActionValue& Value);
    void HandleThrow(const struct FInputActionValue& Value);

    void OnDeath();
    void OnKnockedDown();
    void UpdateStance(float DeltaTime);
    void UpdateCamera(float DeltaTime);
    void UpdateMovementSpeed();
    void CheckInteractable();

    EStance CurrentStance = EStance::Stand;
    EPeekState CurrentPeek = EPeekState::None;
    bool bAiming = false;
    bool bSprinting = false;
    bool bSwimming = false;
    bool bKnockedDown = false;

    // Speeds
    float WalkSpeed = 300.f;
    float CrouchSpeed = 150.f;
    float ProneSpeed = 80.f;
    float SprintSpeed = 500.f;
    float SwimSpeed = 200.f;
    float AimSpeed = 150.f;

    AWeapon* EquippedWeapon = nullptr;
    AActor* CurrentInteractable = nullptr;

    // Camera
    float DefaultFOV = 90.f;
    float AimFOV = 70.f;
    float CurrentFOV = 90.f;

    // Peek offsets
    FVector PeekLeftOffset = FVector(0, -50, 0);
    FVector PeekRightOffset = FVector(0, 50, 0);
};

// Add to PUBGCharacter.h
virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
virtual bool ReplicateSubobjects(UActorChannel* Channel, FOutBunch* Bunch, FReplicationFlags* RepFlags) override;

UPROPERTY(Replicated) EStance CurrentStance = EStance::Stand;
UPROPERTY(Replicated) bool bAiming = false;
UPROPERTY(Replicated) bool bSprinting = false;
UPROPERTY(ReplicatedUsing=OnRep_EquippedWeapon) AWeapon* EquippedWeapon = nullptr;

UFUNCTION() void OnRep_EquippedWeapon();

// Server RPCs
UFUNCTION(Server, Reliable) void ServerStartFire();
UFUNCTION(Server, Reliable) void ServerStopFire();
UFUNCTION(Server, Reliable) void ServerReload();
UFUNCTION(Server, Reliable) void ServerSwitchWeapon();
UFUNCTION(Server, Reliable) void ServerSetStance(EStance NewStance);
UFUNCTION(Server, Reliable) void ServerStartAim();
UFUNCTION(Server, Reliable) void ServerStopAim();

// Multicast RPCs
UFUNCTION(NetMulticast, Reliable) void MulticastPlayFireMontage();
UFUNCTION(NetMulticast, Reliable) void MulticastPlayReloadMontage();
UFUNCTION(NetMulticast, Reliable) void MulticastPlayDeathMontage();

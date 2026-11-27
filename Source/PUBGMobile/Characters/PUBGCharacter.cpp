#include "PUBGCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "HealthComponent.h"
#include "InventoryComponent.h"
#include "Weapon.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetSystemLibrary.h"

APUBGCharacter::APUBGCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    // Camera
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 300.f;
    SpringArm->bUsePawnControlRotation = true;
    SpringArm->SocketOffset = FVector(0, 50, 70);

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
    FollowCamera->FieldOfView = 90.f;

    // Components
    HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
    InventoryComp = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComp"));

    // Capsule
    GetCapsuleComponent()->SetCapsuleHalfHeight(88.f);
    GetCapsuleComponent()->SetCapsuleRadius(34.f);

    // Movement
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0, 540, 0);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 420.f;
    GetCharacterMovement()->AirControl = 0.3f;

    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void APUBGCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Sub = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            if (DefaultMappingContext) Sub->AddMappingContext(DefaultMappingContext, 0);
        }
    }

    HealthComp->OnDeath.AddDynamic(this, &APUBGCharacter::OnDeath);
    HealthComp->OnKnockedDown.AddDynamic(this, &APUBGCharacter::OnKnockedDown);

    // Spawn default weapon
    if (DefaultWeaponClass)
    {
        FActorSpawnParameters P;
        P.Owner = this;
        P.Instigator = this;
        EquippedWeapon = GetWorld()->SpawnActor<AWeapon>(DefaultWeaponClass, P);
        if (EquippedWeapon)
            EquippedWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, "hand_r");
    }

    UpdateMovementSpeed();
}

void APUBGCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    UpdateStance(DeltaTime);
    UpdateCamera(DeltaTime);
    CheckInteractable();

    if (bAiming) ApplyAimAssist();
}

void APUBGCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction) EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APUBGCharacter::Move);
        if (LookAction) EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &APUBGCharacter::Look);
        if (FireAction)
        {
            EIC->BindAction(FireAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleFire);
            EIC->BindAction(FireAction, ETriggerEvent::Completed, this, &APUBGCharacter::HandleFire);
        }
        if (AimAction)
        {
            EIC->BindAction(AimAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleAim);
            EIC->BindAction(AimAction, ETriggerEvent::Completed, this, &APUBGCharacter::HandleAim);
        }
        if (ReloadAction) EIC->BindAction(ReloadAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleReload);
        if (JumpAction) EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleJump);
        if (CrouchAction) EIC->BindAction(CrouchAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleCrouch);
        if (ProneAction) EIC->BindAction(ProneAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleProne);
        if (SprintAction)
        {
            EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleSprint);
            EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &APUBGCharacter::HandleSprint);
        }
        if (InteractAction) EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleInteract);
        if (SwitchWeaponAction) EIC->BindAction(SwitchWeaponAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleSwitchWeapon);
        if (PeekLeftAction)
        {
            EIC->BindAction(PeekLeftAction, ETriggerEvent::Started, this, &APUBGCharacter::HandlePeekLeft);
            EIC->BindAction(PeekLeftAction, ETriggerEvent::Completed, this, &APUBGCharacter::HandlePeekLeft);
        }
        if (PeekRightAction)
        {
            EIC->BindAction(PeekRightAction, ETriggerEvent::Started, this, &APUBGCharacter::HandlePeekRight);
            EIC->BindAction(PeekRightAction, ETriggerEvent::Completed, this, &APUBGCharacter::HandlePeekRight);
        }
        if (ThrowAction) EIC->BindAction(ThrowAction, ETriggerEvent::Started, this, &APUBGCharacter::HandleThrow);
    }
}

void APUBGCharacter::Move(const FInputActionValue& Value)
{
    FVector2D V = Value.Get<FVector2D>();
    if (Controller)
    {
        const FRotator Yaw(0, Controller->GetControlRotation().Yaw, 0);
        const FVector F = FRotationMatrix(Yaw).GetUnitAxis(EAxis::X);
        const FVector R = FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y);
        AddMovementInput(F, V.Y);
        AddMovementInput(R, V.X);
    }
}

void APUBGCharacter::Look(const FInputActionValue& Value)
{
    FVector2D V = Value.Get<FVector2D>();
    AddControllerYawInput(V.X);
    AddControllerPitchInput(V.Y);
}

void APUBGCharacter::HandleFire(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    if (bPressed) StartFire();
    else StopFire();
}

void APUBGCharacter::StartFire()
{
    if (EquippedWeapon) EquippedWeapon->StartFire();
}

void APUBGCharacter::StopFire()
{
    if (EquippedWeapon) EquippedWeapon->StopFire();
}

void APUBGCharacter::Fire()
{
    if (EquippedWeapon)
    {
        EquippedWeapon->FireShot();
    }
}

void APUBGCharacter::Reload()
{
    if (EquippedWeapon) EquippedWeapon->Reload();
}

void APUBGCharacter::HandleAim(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    if (bPressed) StartAim();
    else StopAim();
}

void APUBGCharacter::StartAim()
{
    bAiming = true;
    if (EquippedWeapon)
    {
        float TargetFOV = DefaultFOV / EquippedWeapon->GetStats().ADSFOV * 90.f;
        // Apply scope multiplier
    }
    UpdateMovementSpeed();
}

void APUBGCharacter::StopAim()
{
    bAiming = false;
    UpdateMovementSpeed();
}

void APUBGCharacter::HandleJump(const FInputActionValue& Value)
{
    if (CurrentStance == EStance::Prone) SetStance(EStance::Crouch);
    else if (CurrentStance == EStance::Crouch) SetStance(EStance::Stand);
    else Jump();
}

void APUBGCharacter::HandleCrouch(const FInputActionValue& Value)
{
    if (CurrentStance == EStance::Crouch) SetStance(EStance::Stand);
    else SetStance(EStance::Crouch);
}

void APUBGCharacter::HandleProne(const FInputActionValue& Value)
{
    if (CurrentStance == EStance::Prone) SetStance(EStance::Stand);
    else SetStance(EStance::Prone);
}

void APUBGCharacter::SetStance(EStance NewStance)
{
    CurrentStance = NewStance;
    UpdateMovementSpeed();

    // Adjust capsule height
    switch (NewStance)
    {
        case EStance::Stand:
            GetCapsuleComponent()->SetCapsuleHalfHeight(88.f);
            break;
        case EStance::Crouch:
            GetCapsuleComponent()->SetCapsuleHalfHeight(44.f);
            break;
        case EStance::Prone:
            GetCapsuleComponent()->SetCapsuleHalfHeight(22.f);
            break;
    }
}

void APUBGCharacter::HandleSprint(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    if (bPressed && CurrentStance == EStance::Stand && !bAiming)
    {
        bSprinting = true;
    }
    else
    {
        bSprinting = false;
    }
    UpdateMovementSpeed();
}

void APUBGCharacter::UpdateMovementSpeed()
{
    float Speed = WalkSpeed;
    if (bSprinting) Speed = SprintSpeed;
    else if (bAiming) Speed = AimSpeed;
    else if (CurrentStance == EStance::Crouch) Speed = CrouchSpeed;
    else if (CurrentStance == EStance::Prone) Speed = ProneSpeed;
    else if (bSwimming) Speed = SwimSpeed;

    GetCharacterMovement()->MaxWalkSpeed = Speed;
}

void APUBGCharacter::HandleInteract(const FInputActionValue& Value)
{
    if (CurrentInteractable)
    {
        // Pickup item
        PickupItem(CurrentInteractable);
    }
}

void APUBGCharacter::PickupItem(AActor* Item)
{
    // Add to inventory
    // Destroy item actor
    if (Item) Item->Destroy();
}

void APUBGCharacter::HandleSwitchWeapon(const FInputActionValue& Value)
{
    InventoryComp->SwapWeapon(0); // Toggle between slots
}

void APUBGCharacter::HandlePeekLeft(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    if (bPressed) StartPeekLeft();
    else StopPeekLeft();
}

void APUBGCharacter::StartPeekLeft()
{
    CurrentPeek = EPeekState::Left;
    SpringArm->SocketOffset = PeekLeftOffset;
}

void APUBGCharacter::StopPeekLeft()
{
    CurrentPeek = EPeekState::None;
    SpringArm->SocketOffset = FVector(0, 50, 70);
}

void APUBGCharacter::HandlePeekRight(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    if (bPressed) StartPeekRight();
    else StopPeekRight();
}

void APUBGCharacter::StartPeekRight()
{
    CurrentPeek = EPeekState::Right;
    SpringArm->SocketOffset = PeekRightOffset;
}

void APUBGCharacter::StopPeekRight()
{
    CurrentPeek = EPeekState::None;
    SpringArm->SocketOffset = FVector(0, 50, 70);
}

void APUBGCharacter::HandleThrow(const FInputActionValue& Value)
{
    ThrowGrenade();
}

void APUBGCharacter::ThrowGrenade()
{
    // Spawn grenade projectile
}

void APUBGCharacter::CheckInteractable()
{
    // Sphere trace for nearby items
    FVector Start = GetActorLocation();
    TArray<FHitResult> Hits;
    FCollisionShape Shape = FCollisionShape::MakeSphere(200.f);
    GetWorld()->SweepMultiByChannel(Hits, Start, Start, FQuat::Identity, ECC_Visibility, Shape);

    for (const FHitResult& Hit : Hits)
    {
        if (Hit.GetActor() && Hit.GetActor()->ActorHasTag("Loot"))
        {
            CurrentInteractable = Hit.GetActor();
            return;
        }
    }
    CurrentInteractable = nullptr;
}

void APUBGCharacter::UpdateStance(float DeltaTime)
{
    // Smooth stance transitions
}

void APUBGCharacter::UpdateCamera(float DeltaTime)
{
    // Smooth FOV transition
    float TargetFOV = bAiming ? AimFOV : DefaultFOV;
    CurrentFOV = FMath::FInterpTo(CurrentFOV, TargetFOV, DeltaTime, 10.f);
    FollowCamera->SetFieldOfView(CurrentFOV);

    // Spring arm length based on stance
    float TargetArmLength = 300.f;
    if (CurrentStance == EStance::Prone) TargetArmLength = 200.f;
    else if (CurrentStance == EStance::Crouch) TargetArmLength = 250.f;
    SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetArmLength, DeltaTime, 5.f);
}

void APUBGCharacter::OnDeath()
{
    // Death animation
    // Drop loot
    // Enable spectator
    DisableInput(Cast<APlayerController>(Controller));

    // Drop all items
    // ...

    // Enable ragdoll
    GetMesh()->SetSimulatePhysics(true);
    GetMesh()->SetCollisionProfileName("Ragdoll");
}

void APUBGCharacter::OnKnockedDown()
{
    // Knocked down state
    bKnockedDown = true;
    GetCharacterMovement()->DisableMovement();

    // Play knocked down animation
    // Crawl slowly
    GetCharacterMovement()->MaxWalkSpeed = 50.f;

    // Timer to bleed out
    GetWorldTimerManager().SetTimer(KnockoutTimer, this, &APUBGCharacter::OnDeath, 60.f, false);
}

void APUBGCharacter::ApplyAimAssist()
{
    // Auto-aim towards nearest enemy
    FVector Start = FollowCamera->GetComponentLocation();
    FVector End = Start + FollowCamera->GetForwardVector() * 5000.f;

    FCollisionShape Shape = FCollisionShape::MakeSphere(50.f);
    FHitResult Hit;
    if (GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Pawn, Shape))
    {
        if (APUBGCharacter* Enemy = Cast<APUBGCharacter>(Hit.GetActor()))
        {
            if (Enemy != this && Enemy->HealthComp->IsAlive())
            {
                FVector DirToEnemy = (Enemy->GetActorLocation() - Start).GetSafeNormal();
                FRotator TargetRot = DirToEnemy.Rotation();
                FRotator CurrentRot = GetControlRotation();
                FRotator NewRot = FMath::RInterpTo(CurrentRot, TargetRot, GetWorld()->GetDeltaSeconds(), 0.2f);
                SetControlRotation(NewRot);
            }
        }
    }
}

// PUBGCharacter (Replication Implementation)
#include "Net/UnrealNetwork.h"

void APUBGCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(APUBGCharacter, CurrentStance);
    DOREPLIFETIME(APUBGCharacter, bAiming);
    DOREPLIFETIME(APUBGCharacter, bSprinting);
    DOREPLIFETIME(APUBGCharacter, EquippedWeapon);
}

void APUBGCharacter::ServerStartFire_Implementation()
{
    if (EquippedWeapon) EquippedWeapon->StartFire();
    MulticastPlayFireMontage();
}

void APUBGCharacter::ServerStopFire_Implementation()
{
    if (EquippedWeapon) EquippedWeapon->StopFire();
}

void APUBGCharacter::ServerReload_Implementation()
{
    if (EquippedWeapon) EquippedWeapon->Reload();
    MulticastPlayReloadMontage();
}

void APUBGCharacter::ServerSwitchWeapon_Implementation()
{
    InventoryComp->SwapWeapon(0);
}

void APUBGCharacter::ServerSetStance_Implementation(EStance NewStance)
{
    SetStance(NewStance);
}

void APUBGCharacter::ServerStartAim_Implementation()
{
    StartAim();
}

void APUBGCharacter::ServerStopAim_Implementation()
{
    StopAim();
}

void APUBGCharacter::MulticastPlayFireMontage_Implementation()
{
    if (EquippedWeapon && EquippedWeapon->FireMontage)
    {
        if (UAnimInstance* Anim = GetMesh()->GetAnimInstance())
            Anim->Montage_Play(EquippedWeapon->FireMontage, 1.f);
    }
}

void APUBGCharacter::MulticastPlayReloadMontage_Implementation()
{
    if (EquippedWeapon && EquippedWeapon->ReloadMontage)
    {
        if (UAnimInstance* Anim = GetMesh()->GetAnimInstance())
            Anim->Montage_Play(EquippedWeapon->ReloadMontage, 1.f);
    }
}

void APUBGCharacter::MulticastPlayDeathMontage_Implementation()
{
    // Death animation on all clients
}

void APUBGCharacter::OnRep_EquippedWeapon()
{
    // Update weapon mesh on clients
}

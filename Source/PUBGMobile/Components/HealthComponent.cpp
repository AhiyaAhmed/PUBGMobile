#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"

UHealthComponent::UHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    UpdateBoost(DeltaTime);
}

void UHealthComponent::ApplyDamage(float Amount, AActor* Instigator, bool bIsHeadshot)
{
    if (bDead || bKnockedDown) return;

    float FinalDamage = Amount;

    // Headshot multiplier
    if (bIsHeadshot)
    {
        if (HelmetLevel != EArmorLevel::None)
        {
            float Absorption = GetHelmetAbsorption();
            float Absorbed = FinalDamage * Absorption;
            FinalDamage -= Absorbed;
            // Damage helmet
            CurrentArmor = FMath::Max(0.f, CurrentArmor - Absorbed * 0.5f);
            OnArmorChanged.Broadcast(CurrentArmor, MaxArmor);
        }
        else
        {
            FinalDamage *= 2.5f; // Headshot multiplier without helmet
        }
    }
    else
    {
        if (VestLevel != EArmorLevel::None)
        {
            float Absorption = GetVestAbsorption();
            float Absorbed = FinalDamage * Absorption;
            FinalDamage -= Absorbed;
            CurrentArmor = FMath::Max(0.f, CurrentArmor - Absorbed * 0.5f);
            OnArmorChanged.Broadcast(CurrentArmor, MaxArmor);
        }
    }

    CurrentHealth = FMath::Clamp(CurrentHealth - FinalDamage, 0.f, MaxHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

    if (CurrentHealth <= 0.f)
    {
        // Knocked down (if has teammates) or death
        bKnockedDown = true;
        OnKnockedDown.Broadcast();
    }
}

void UHealthComponent::ApplyHeal(float Amount)
{
    if (bDead) return;
    CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.f, MaxHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void UHealthComponent::ApplyBoost(float Amount)
{
    if (bDead) return;
    Boost = FMath::Clamp(Boost + Amount, 0.f, MaxBoost);
}

void UHealthComponent::EquipHelmet(EArmorLevel Level)
{
    HelmetLevel = Level;
    // Set max armor based on level
    switch (Level)
    {
        case EArmorLevel::Level1: MaxArmor = 100.f; break;
        case EArmorLevel::Level2: MaxArmor = 150.f; break;
        case EArmorLevel::Level3: MaxArmor = 230.f; break;
        default: MaxArmor = 0.f; break;
    }
    CurrentArmor = MaxArmor;
    OnArmorChanged.Broadcast(CurrentArmor, MaxArmor);
}

void UHealthComponent::EquipVest(EArmorLevel Level)
{
    VestLevel = Level;
    switch (Level)
    {
        case EArmorLevel::Level1: MaxArmor = 200.f; break;
        case EArmorLevel::Level2: MaxArmor = 220.f; break;
        case EArmorLevel::Level3: MaxArmor = 250.f; break;
        default: MaxArmor = 0.f; break;
    }
    CurrentArmor = MaxArmor;
    OnArmorChanged.Broadcast(CurrentArmor, MaxArmor);
}

void UHealthComponent::RemoveHelmet() { HelmetLevel = EArmorLevel::None; }
void UHealthComponent::RemoveVest() { VestLevel = EArmorLevel::None; }

float UHealthComponent::GetHealthPercent() const { return MaxHealth > 0 ? CurrentHealth / MaxHealth : 0.f; }
float UHealthComponent::GetArmorPercent() const { return MaxArmor > 0 ? CurrentArmor / MaxArmor : 0.f; }

bool UHealthComponent::IsHeadshotProtected() const
{
    return HelmetLevel != EArmorLevel::None && CurrentArmor > 0.f;
}

float UHealthComponent::GetHelmetAbsorption() const
{
    switch (HelmetLevel)
    {
        case EArmorLevel::Level1: return 0.30f;
        case EArmorLevel::Level2: return 0.40f;
        case EArmorLevel::Level3: return 0.55f;
        default: return 0.f;
    }
}

float UHealthComponent::GetVestAbsorption() const
{
    switch (VestLevel)
    {
        case EArmorLevel::Level1: return 0.30f;
        case EArmorLevel::Level2: return 0.40f;
        case EArmorLevel::Level3: return 0.55f;
        default: return 0.f;
    }
}

void UHealthComponent::UpdateBoost(float DeltaTime)
{
    if (Boost > 0.f)
    {
        Boost = FMath::Max(0.f, Boost - 2.f * DeltaTime); // Boost decays over time
        // Boost regenerates health
        if (Boost > 60.f && CurrentHealth < MaxHealth)
        {
            CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + 1.f * DeltaTime);
            OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
        }
    }
}

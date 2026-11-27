#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, Current, float, Max);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnArmorChanged, float, Current, float, Max);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnKnockedDown);

UENUM(BlueprintType)
enum class EArmorLevel : uint8 { None, Level1, Level2, Level3 };

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PUBGMOBILE_API UHealthComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UHealthComponent();

    // Damage
    UFUNCTION(BlueprintCallable) void ApplyDamage(float Amount, AActor* Instigator, bool bIsHeadshot);
    UFUNCTION(BlueprintCallable) void ApplyHeal(float Amount);
    UFUNCTION(BlueprintCallable) void ApplyBoost(float Amount);

    // Armor
    UFUNCTION(BlueprintCallable) void EquipHelmet(EArmorLevel Level);
    UFUNCTION(BlueprintCallable) void EquipVest(EArmorLevel Level);
    UFUNCTION(BlueprintCallable) void RemoveHelmet();
    UFUNCTION(BlueprintCallable) void RemoveVest();

    // State
    UFUNCTION(BlueprintPure) float GetHealthPercent() const;
    UFUNCTION(BlueprintPure) float GetArmorPercent() const;
    UFUNCTION(BlueprintPure) bool IsAlive() const { return CurrentHealth > 0.f; }
    UFUNCTION(BlueprintPure) bool IsKnockedDown() const { return bKnockedDown; }
    UFUNCTION(BlueprintPure) bool IsHeadshotProtected() const;

    // Getters
    UFUNCTION(BlueprintPure) float GetCurrentHealth() const { return CurrentHealth; }
    UFUNCTION(BlueprintPure) float GetMaxHealth() const { return MaxHealth; }
    UFUNCTION(BlueprintPure) float GetCurrentArmor() const { return CurrentArmor; }
    UFUNCTION(BlueprintPure) float GetMaxArmor() const { return MaxArmor; }
    UFUNCTION(BlueprintPure) EArmorLevel GetHelmetLevel() const { return HelmetLevel; }
    UFUNCTION(BlueprintPure) EArmorLevel GetVestLevel() const { return VestLevel; }
    UFUNCTION(BlueprintPure) float GetBoost() const { return Boost; }

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Health") float MaxHealth = 100.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Health") float MaxArmor = 100.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Health") float MaxBoost = 100.f;

    UPROPERTY(BlueprintAssignable) FOnHealthChanged OnHealthChanged;
    UPROPERTY(BlueprintAssignable) FOnArmorChanged OnArmorChanged;
    UPROPERTY(BlueprintAssignable) FOnDeath OnDeath;
    UPROPERTY(BlueprintAssignable) FOnKnockedDown OnKnockedDown;

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    float CurrentHealth = 0.f;
    float CurrentArmor = 0.f;
    float Boost = 0.f;
    EArmorLevel HelmetLevel = EArmorLevel::None;
    EArmorLevel VestLevel = EArmorLevel::None;
    bool bKnockedDown = false;
    bool bDead = false;

    // Armor absorption
    float GetHelmetAbsorption() const;
    float GetVestAbsorption() const;

    // Boost decay
    void UpdateBoost(float DeltaTime);
};

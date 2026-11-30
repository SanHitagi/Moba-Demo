// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GenericTeamAgentInterface.h"
#include "GameFramework/Character.h"
#include "Interface/CombatInterface.h"
#include "Interface/HighlightInterface.h"
#include "Engine/DataTable.h" 
#include "CharacterBase.generated.h"

class UFloatingTextWidgetComponent;
struct FGameplayTag;
class UWidgetComponent;
class UGameplayEffect;
class UGameplayAbility;
class UAttributeSet;
class UAbilitySystemComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputAction;

USTRUCT(BlueprintType)
struct FCommonAttributeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PhysicalPower = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MagicPower = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PhysicalResistance = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MagicResistance = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveSpeed = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeed = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackRange = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageReduction = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealthRegen = 0.f;
};

UCLASS()
class LOLDEMO_API ACharacterBase : public ACharacter, public IGenericTeamAgentInterface, public IHighlightInterface, public IAbilitySystemInterface , public ICombatInterface
{
	GENERATED_BODY()

public:
	ACharacterBase();
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	
	//Base
	virtual FGenericTeamId GetGenericTeamId() const override;
	virtual void SetGenericTeamId(FGenericTeamId GenericTeamId);
	void OnDeadTagChanged(const FGameplayTag Tag, int32 NewCount);
	virtual void Die();
	virtual void BeginPlay() override;
	UFUNCTION(BlueprintCallable)
	bool IsDead() const;
	void SetDead(bool InDead);
	UAnimMontage* GetBasicAttackMontage();
	
	//Combat
	void SetAttackTarget(AActor* Target);
	UFUNCTION(BlueprintCallable)
	AActor* GetAttackTarget();
	
	//Highlight Interface
	virtual void HighlightActor_Implementation() override;
	virtual void UnHighlightActor_Implementation() override;
	
	//Components
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UFUNCTION(BlueprintCallable)
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
	
	void ShowDamageNumber(float Damage, bool bCritical, FGameplayTag DamageType);
	
	void OnTakenDamage(float Damage, bool bCritical, AActor* Taker, AActor* Attacker, FGameplayTag DamageType);

protected:
	
	
	virtual void InitializeAbilityActorInfo();
	void AddBasicAbility() const;
	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level);
	UFUNCTION()
	void OnRep_Dead();
	
	//Attribute
	virtual void InitializeCommonAttributes();
	
	//Delegate
	FOnTakeDamageSignature OnTakeDamageDelegate;
	
	//Base Info
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Info | Base Info")
	FGenericTeamId TeamID;
	UPROPERTY(BlueprintReadOnly, Replicated)
	AActor* AttackTarget;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Dead)
	bool bDead = false;
	
	TWeakObjectPtr<AActor> LastInstigator;
	
	//Montage
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character Info | Montage")
	UAnimMontage* DeathMontage;
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Character Info | Montageo")
	UAnimMontage* BasicAttackMontage;
	
	//Component
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
	UPROPERTY(EditAnywhere, Category="Character Info | Ability")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	
	//Attribute
	UPROPERTY(EditAnywhere , BlueprintReadOnly , Category="Character Info | Attribute")
	TSubclassOf<UGameplayEffect> DefaultCommonAttributeClass;
	UPROPERTY(EditDefaultsOnly, Category = "Character Info | Attribute")
	TObjectPtr<UDataTable> CommonAttributeTable;
	UPROPERTY(EditDefaultsOnly, Category = "Character Info | Attribute")
	FName AttributeRowName;
	UPROPERTY(EditAnywhere , BlueprintReadOnly , Category="Character Info | Attribute")
	TSubclassOf<UGameplayEffect> HealthRegenEffectClass;
	
	//Health Bar
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;
	UPROPERTY(EditDefaultsOnly, Category = "Character Info | UI")
	TSubclassOf<UFloatingTextWidgetComponent> FloatingTextWidgetClass;
	UPROPERTY(EditDefaultsOnly, Category = "Character Info | UI")
	FVector FloatingTextOffset;
};

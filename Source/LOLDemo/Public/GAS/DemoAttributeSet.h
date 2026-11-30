// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "DemoAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

template<class T>
using TStaticFuncPtr = typename TBaseStaticDelegateInstance<T , FDefaultDelegateUserPolicy>::FFuncPtr;

DECLARE_MULTICAST_DELEGATE_FiveParams(FOnDamageSignature, float /*Damage*/, bool /*bCritical*/, AActor* /*TakenActor*/,AActor* /*AttackActor*/, FGameplayTag /*DamageType*/);

UCLASS()
class LOLDEMO_API UDemoAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	UDemoAttributeSet();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	UFUNCTION(BlueprintPure, Category = "Attributes")
	static TArray<FGameplayAttribute> GetAllAttributes();
	
	TMap<FGameplayTag , TStaticFuncPtr<FGameplayAttribute()>> TagToAttribute;
	
	bool bAttributesInitialized = false;
	bool bSuppressHealthSync = false;
	
	FOnDamageSignature OnDamageDelegate;
	
	//Attributes
	//Common
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_Health, Category = "Attributes")
	FGameplayAttributeData Health;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_MaxHealth, Category = "Attributes")
	FGameplayAttributeData MaxHealth;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_PhysicalPower, Category = "Attributes")
	FGameplayAttributeData PhysicalPower;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_MagicPower, Category = "Attributes")
	FGameplayAttributeData MagicPower;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_PhysicalResistance, Category = "Attributes")
	FGameplayAttributeData PhysicalResistance;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_MagicResistance, Category = "Attributes")
	FGameplayAttributeData MagicResistance;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_MoveSpeed, Category = "Attributes")
	FGameplayAttributeData MoveSpeed;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_AttackSpeed, Category = "Attributes")
	FGameplayAttributeData AttackSpeed;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_AttackRange, Category = "Attributes")
	FGameplayAttributeData AttackRange;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_DamageReduction, Category = "Attributes")
	FGameplayAttributeData DamageReduction;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_HealthRegen, Category = "Attributes")
	FGameplayAttributeData HealthRegen;
	
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_Mana, Category = "Attributes")
	FGameplayAttributeData Mana;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_MaxMana, Category = "Attributes")
	FGameplayAttributeData MaxMana;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_CooldownReduction, Category = "Attributes")
	FGameplayAttributeData CooldownReduction;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_CriticalChance, Category = "Attributes")
	FGameplayAttributeData CriticalChance;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_CriticalMultiplier, Category = "Attributes")
	FGameplayAttributeData CriticalMultiplier;
	
	
	
	/*
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_FixedPhysicalPenetration, Category = "Attributes")
	FGameplayAttributeData FixedPhysicalPenetration;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_PercentagePhysicalPenetration, Category = "Attributes")
	FGameplayAttributeData PercentagePhysicalPenetration;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_FixedMagicPenetration, Category = "Attributes")
	FGameplayAttributeData FixedMagicPenetration;
	UPROPERTY(BlueprintReadOnly , ReplicatedUsing = OnRep_PercentageMagicPenetration, Category = "Attributes")
	FGameplayAttributeData PercentageMagicPenetration;*/
	
	
	//Macros
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, Health);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, MaxHealth);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, PhysicalPower);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, MagicPower);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, PhysicalResistance);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, MagicResistance);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, MoveSpeed);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, AttackSpeed);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, AttackRange);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, DamageReduction);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, HealthRegen);
	
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, Mana);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, MaxMana);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, CooldownReduction);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, CriticalChance);
	ATTRIBUTE_ACCESSORS(UDemoAttributeSet, CriticalMultiplier);
	
	//Functions
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& PreviousHealth) const;
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& PreviousMaxHealth) const;
	UFUNCTION()
	void OnRep_PhysicalPower(const FGameplayAttributeData& PreviousPhysicalPower) const;
	UFUNCTION()
	void OnRep_MagicPower(const FGameplayAttributeData& PreviousMagicPower) const;
	UFUNCTION()
	void OnRep_PhysicalResistance(const FGameplayAttributeData& PreviousPhysicalResistance) const;
	UFUNCTION()
	void OnRep_MagicResistance(const FGameplayAttributeData& PreviousMagicResistance) const;
	UFUNCTION()
	void OnRep_MoveSpeed(const FGameplayAttributeData& PreviousMoveSpeed) const;
	UFUNCTION()
	void OnRep_AttackSpeed(const FGameplayAttributeData& PreviousAttackSpeed) const;
	UFUNCTION()
	void OnRep_AttackRange(const FGameplayAttributeData& PreviousAttackRange) const;
	UFUNCTION()
	void OnRep_DamageReduction(const FGameplayAttributeData& PreviousDamageReduction) const;
	UFUNCTION()
	void OnRep_HealthRegen(const FGameplayAttributeData& PreviousHealthRegen) const;
	
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& PreviousMana) const;
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& PreviousMaxMana) const;
	UFUNCTION()
	void OnRep_CooldownReduction(const FGameplayAttributeData& PreviousCooldownReduction) const;
	UFUNCTION()
	void OnRep_CriticalChance(const FGameplayAttributeData& PreviousCriticalChance) const;
	UFUNCTION()
	void OnRep_CriticalMultiplier(const FGameplayAttributeData& PreviousCriticalMultiplier) const;
};

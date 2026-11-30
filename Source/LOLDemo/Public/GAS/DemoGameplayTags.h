// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

struct FDemoGameplayTags
{
public:
	static FDemoGameplayTags Get() {return GameplayTags; }
	static void InitializeNativeGameplayTags();
	
	//Tags
	//Common Ability
	FGameplayTag Ability_Common_BasicAttack;
	FGameplayTag Ability_Common_Recall;
	
	//AI
	FGameplayTag Ability_Minion_BasicAttack;
	
	//Damage Type
	FGameplayTag Damage_Type_Physical;
	FGameplayTag Damage_Type_Magical;
	FGameplayTag Damage_Type_True;
	
	//Attribute
	//Common
	FGameplayTag Attribute_Common_Health;
	FGameplayTag Attribute_Common_MaxHealth;
	FGameplayTag Attribute_Common_PhysicalPower;
	FGameplayTag Attribute_Common_MagicPower;
	FGameplayTag Attribute_Common_PhysicalResistance;
	FGameplayTag Attribute_Common_MagicResistance;
	FGameplayTag Attribute_Common_MoveSpeed;
	FGameplayTag Attribute_Common_AttackSpeed;
	FGameplayTag Attribute_Common_AttackRange;
	FGameplayTag Attribute_Common_DamageReduction;
	FGameplayTag Attribute_Common_HealthRegen;
	
	//Player
	FGameplayTag Attribute_Player_Mana;
	FGameplayTag Attribute_Player_MaxMana;
	FGameplayTag Attribute_Player_CooldownReduction;
	FGameplayTag Attribute_Player_CriticalChance;
	FGameplayTag Attribute_Player_CriticalMultiplier;
	
	//Cooldown
	FGameplayTag Cooldown_Common_BasicAttack;
	
	//Event
	FGameplayTag Event_AttackHit;
	
	//Input
	FGameplayTag Input_Attack;
	FGameplayTag Input_Move;
	FGameplayTag Input_Skill1;
	FGameplayTag Input_Skill2;
	FGameplayTag Input_Skill3;
	FGameplayTag Input_Skill4;
	FGameplayTag Input_Recall;
	
	//Effect
	//Buff
	FGameplayTag Effect_Buff_SpeedUp;
	FGameplayTag Effect_Buff_BonusDamage;
	FGameplayTag Effect_Buff_ReduceDamage;
	FGameplayTag Effect_Buff_Shield;
	FGameplayTag Effect_Buff_Item;
	
	//Debuff
	FGameplayTag Effect_Debuff_SpeedDown;
	FGameplayTag Effect_Debuff_Silence;
	FGameplayTag Effect_Debuff_Stun;
	FGameplayTag Effect_Debuff_Restriction;
	
	//Data
	FGameplayTag Data_Magnitude;
	FGameplayTag Data_BaseDamage;
	FGameplayTag Data_PhysicalScaling;
	FGameplayTag Data_MagicalScaling;
	FGameplayTag Data_DamageType;
	FGameplayTag Data_CriticalMultiplier;
	
	
	//Skill
	FGameplayTag Ability_Q;
	FGameplayTag Ability_W;
	FGameplayTag Ability_E;
	FGameplayTag Ability_R;
	FGameplayTag Ability_P;
	
	//Cooldown
	FGameplayTag Cooldown_Q;
	FGameplayTag Cooldown_W;
	FGameplayTag Cooldown_E;
	FGameplayTag Cooldown_R;
	FGameplayTag Cooldown_P;
	FGameplayTag Cooldown_A;
	
	//State
	FGameplayTag State_Dead;
	FGameplayTag State_InCombat;
	FGameplayTag State_WaitTarget;

	
private:
	static FDemoGameplayTags GameplayTags;
};

	

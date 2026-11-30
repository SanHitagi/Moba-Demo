// LOL Demo by lan 2026


#include "GAS/DemoGameplayTags.h"

#include "GameplayTagsManager.h"

FDemoGameplayTags FDemoGameplayTags::GameplayTags;

void FDemoGameplayTags::InitializeNativeGameplayTags()
{
	//Common Ability
	GameplayTags.Ability_Common_BasicAttack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Common.BasicAttack") , FString("Basic attack ability."));
	GameplayTags.Ability_Common_Recall = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Common.Recall") , FString("Recall ability."));
	GameplayTags.Ability_Minion_BasicAttack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Minion.BasicAttack") , FString("Minion basic attack ability."));
	
	//Damage Type
	GameplayTags.Damage_Type_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Damage.Type.Physical") , FString("Physical type damage."));
	GameplayTags.Damage_Type_Magical = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Damage.Type.Magical") , FString("Magical type damage."));
	GameplayTags.Damage_Type_True = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Damage.Type.True") , FString("True type damage."));
	
	//Attribute Common
	GameplayTags.Attribute_Common_Health = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.Health") , FString("Health attribute."));
	GameplayTags.Attribute_Common_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.MaxHealth") , FString("MaxHealth attribute."));
	GameplayTags.Attribute_Common_PhysicalPower = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.PhysicalPower") , FString("PhysicalPower attribute."));
	GameplayTags.Attribute_Common_MagicPower = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.MagicPower") , FString("MagicPower attribute."));
	GameplayTags.Attribute_Common_PhysicalResistance = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.PhysicalResistance") , FString("PhysicalResistance attribute."));
	GameplayTags.Attribute_Common_MagicResistance = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.MagicResistance") , FString("MagicResistance attribute."));
	GameplayTags.Attribute_Common_MoveSpeed = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.MoveSpeed") , FString("MoveSpeed attribute."));
	GameplayTags.Attribute_Common_AttackSpeed = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.AttackSpeed") , FString("AttackSpeed attribute."));
	GameplayTags.Attribute_Common_AttackRange = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.AttackRange") , FString("AttackRange attribute."));
	GameplayTags.Attribute_Common_DamageReduction = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.DamageReduction") , FString("DamageReduction attribute."));
	GameplayTags.Attribute_Common_HealthRegen = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Common.HealthRegen") , FString("HealthRegen attribute."));
	
	//Attribute Player
	GameplayTags.Attribute_Player_Mana = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Player.Mana") , FString("Mana player attribute."));
	GameplayTags.Attribute_Player_MaxMana = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Player.MaxMana") , FString("MaxMana player attribute."));
	GameplayTags.Attribute_Player_CooldownReduction = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Player.CooldownReduction") , FString("CooldownReduction player attribute."));
	GameplayTags.Attribute_Player_CriticalChance = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Player.CriticalChance") , FString("CriticalChance player attribute."));
	GameplayTags.Attribute_Player_CriticalMultiplier = UGameplayTagsManager::Get().AddNativeGameplayTag(
			FName("Attribute.Player.CriticalMultiplier") , FString("CriticalMultiplier player attribute."));
	
	//Cooldown
	GameplayTags.Cooldown_Common_BasicAttack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Common.BasicAttack") , FString("Basic attack cooldown."));
	
	//Event
	GameplayTags.Event_AttackHit = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Event.AttackHit") , FString("Attack hit event."));
	
	//Input
	GameplayTags.Input_Attack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Input.Attack") , FString("Input attack button."));
	GameplayTags.Input_Move = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Input.Move") , FString("Input move button."));
	GameplayTags.Input_Skill1 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Input.Skill1") , FString("Input skill 1 button."));
	GameplayTags.Input_Skill2 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Input.Skill2") , FString("Input skill 2 button."));
	GameplayTags.Input_Skill3 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Input.Skill3") , FString("Input skill 3 button."));
	GameplayTags.Input_Skill4 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Input.Skill4") , FString("Input skill 4 button."));
	GameplayTags.Input_Recall = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Input.Recall") , FString("Input recall button."));
	
	//Effect
	//Buff
	GameplayTags.Effect_Buff_SpeedUp = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Buff.SpeedUp") , FString("Speed up effect buff."));
	GameplayTags.Effect_Buff_BonusDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Buff.BonusDamage") , FString("Bonus damage effect buff."));
	GameplayTags.Effect_Buff_ReduceDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Buff.ReduceDamage") , FString("Reduce damage effect buff."));
	GameplayTags.Effect_Buff_Shield = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Buff.Shield") , FString("Shield effect buff."));
	GameplayTags.Effect_Buff_Item = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Buff.Item") , FString("Item effect buff."));
	
	//Debuff
	GameplayTags.Effect_Debuff_SpeedDown = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Debuff.SpeedDown") , FString("Speed down effect debuff."));
	GameplayTags.Effect_Debuff_Silence = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Debuff.Silence") , FString("Silence effect debuff."));
	GameplayTags.Effect_Debuff_Stun = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Debuff.Stun") , FString("Stun effect debuff."));
	GameplayTags.Effect_Debuff_Restriction = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effect.Debuff.Restriction") , FString("Restriction effect debuff."));
	
	//Data
	GameplayTags.Data_Magnitude = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Data.Magnitude") , FString("Effect data magnitude."));
	GameplayTags.Data_BaseDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Data.BaseDamage") , FString("Effect data base damage."));
	GameplayTags.Data_PhysicalScaling = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Data.PhysicalScaling") , FString("Effect data physical scaling."));
	GameplayTags.Data_MagicalScaling = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Data.MagicalScaling") , FString("Effect data magical scaling."));
	GameplayTags.Data_DamageType = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Data.DamageType") , FString("Effect data damage type."));
	GameplayTags.Data_CriticalMultiplier = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Data.CriticalMultiplier") , FString("Effect data critical multiplier."));
	
	//Skill
	GameplayTags.Ability_Q = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Q") , FString("Skill Q."));
	GameplayTags.Ability_W = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.W") , FString("Skill W."));
	GameplayTags.Ability_E = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.E") , FString("Skill E."));
	GameplayTags.Ability_R = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.R") , FString("Skill R."));
	GameplayTags.Ability_P = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.P") , FString("Skill P."));
	
	//Cooldown
	GameplayTags.Cooldown_Q = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Q") , FString("Cooldown of skill Q."));
	GameplayTags.Cooldown_W = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.W") , FString("Cooldown of skill W."));
	GameplayTags.Cooldown_E = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.E") , FString("Cooldown of skill E."));
	GameplayTags.Cooldown_R = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.R") , FString("Cooldown of skill R."));
	GameplayTags.Cooldown_P = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.P") , FString("Cooldown of skill passive."));
	GameplayTags.Cooldown_A = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.A") , FString("Cooldown of basic attack."));
	
	
	
	//State
	GameplayTags.State_Dead = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("State.Dead") , FString("Dead state."));
	GameplayTags.State_InCombat = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("State.InCombat") , FString("In combat state."));
	GameplayTags.State_WaitTarget = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("State.WaitTarget") , FString("Wait target state."));
	
}




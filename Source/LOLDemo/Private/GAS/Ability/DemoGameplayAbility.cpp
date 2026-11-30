// LOL Demo by lan 2026


#include "GAS/Ability/DemoGameplayAbility.h"

#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"

UDemoGameplayAbility::UDemoGameplayAbility()
{
	StartupInputTagsContainer.AddTag(StartupInputTags);
}

bool UDemoGameplayAbility::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (IsSkillBlocked() || GetAbilitySystemComponentFromActorInfo()->HasMatchingGameplayTag(FDemoGameplayTags::Get().State_Dead))
	{
		return false;
	}
	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

bool UDemoGameplayAbility::IsSkillBlocked() const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC) return false;

	// ★ 豁免名单：普攻、召唤师技能、装备不受沉默影响
	if (AbilityTags.HasTag(FDemoGameplayTags::Get().Ability_Common_BasicAttack))
		return false;

	// ★ 会禁技能的控制
	FGameplayTagContainer BlockingTags;
	BlockingTags.AddTag(FDemoGameplayTags::Get().Effect_Debuff_Silence);
	BlockingTags.AddTag(FDemoGameplayTags::Get().Effect_Debuff_Stun);

	return ASC->HasAnyMatchingGameplayTags(BlockingTags);
}

float UDemoGameplayAbility::GetManaCost(const int32 AbilityLevel) const
{
	float Result = 0.f;
	if (const UGameplayEffect* CoseEffect = GetCostGameplayEffect())
	{
		for (FGameplayModifierInfo Info : CoseEffect->Modifiers)
		{
			if (Info.Attribute == UDemoAttributeSet::GetManaAttribute())
			{
				Info.ModifierMagnitude.GetStaticMagnitudeIfPossible(AbilityLevel, Result);
				break;
			}
		}
	}
	return Result;
}

float UDemoGameplayAbility::GetCooldown(const int32 AbilityLevel) const
{
	float Result = 0.f;
	if (const UGameplayEffect* CooldownEffect = GetCooldownGameplayEffect())
	{
		CooldownEffect->DurationMagnitude.GetStaticMagnitudeIfPossible(AbilityLevel, Result);
	}
	return Result;
}

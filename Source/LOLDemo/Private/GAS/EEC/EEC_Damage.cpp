// LOL Demo by lan 2026


#include "GAS/EEC/EEC_Damage.h"

#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"


UEEC_Damage::UEEC_Damage()
{
	
}

void UEEC_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                         FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	const UAbilitySystemComponent* SourceAsc = ExecutionParams.GetSourceAbilitySystemComponent();
	const UAbilitySystemComponent* TargetAsc = ExecutionParams.GetTargetAbilitySystemComponent();
	if (!SourceAsc || !TargetAsc) return;

	const auto& Tags = FDemoGameplayTags::Get();

	// 伤害参数（基本伤害 | 攻击力加成 | 法术强度加成）
	const float BaseDamage = Spec.GetSetByCallerMagnitude(Tags.Data_BaseDamage,   false, 0.f);
	const float ADScaling  = Spec.GetSetByCallerMagnitude(Tags.Data_PhysicalScaling,    false, 0.f);
	const float APScaling  = Spec.GetSetByCallerMagnitude(Tags.Data_MagicalScaling,    false, 0.f);
	const float CriticalMultiplier  = Spec.GetSetByCallerMagnitude(Tags.Data_CriticalMultiplier,    false, 0.f);

	// 攻击者属性
	const float AD = SourceAsc->GetNumericAttribute(UDemoAttributeSet::GetPhysicalPowerAttribute());
	const float AP = SourceAsc->GetNumericAttribute(UDemoAttributeSet::GetMagicPowerAttribute());
	
	// 被攻击者属性
	const float DamageReduction = TargetAsc->GetNumericAttribute(UDemoAttributeSet::GetDamageReductionAttribute());
	const float MagicalResistance = TargetAsc->GetNumericAttribute(UDemoAttributeSet::GetMagicResistanceAttribute());
	const float PhysicalResistance = TargetAsc->GetNumericAttribute(UDemoAttributeSet::GetPhysicalResistanceAttribute());
	
	// 伤害公式
	const float RawDamage = (BaseDamage + AD * ADScaling + AP * APScaling) * CriticalMultiplier;
	
	// 判断伤害类型
	FGameplayTagContainer AssetTags;
	Spec.GetAllAssetTags(AssetTags);          // 含 DynamicAssetTags

	float FinalDamage = 0.f;
	
	if (AssetTags.HasTag(Tags.Damage_Type_Magical))
	{
		FinalDamage = RawDamage * (100.f / (100.f + FMath::Max(MagicalResistance, 0.f)));
		FinalDamage *= (1.f - FMath::Clamp(DamageReduction, 0.f, 1.f));
	}
	else if (AssetTags.HasTag(Tags.Damage_Type_Physical))
	{
		FinalDamage = RawDamage * (100.f / (100.f + FMath::Max(PhysicalResistance, 0.f)));
		FinalDamage *= (1.f - FMath::Clamp(DamageReduction, 0.f, 1.f));
	}
	else  //AssetTags.HasTag(Tags.Damage_Type_True) 真实伤害
	{
		FinalDamage = RawDamage;
	}

	OutExecutionOutput.AddOutputModifier(
		FGameplayModifierEvaluatedData(
			UDemoAttributeSet::GetHealthAttribute(),
			EGameplayModOp::Additive,
			-FinalDamage));
}

// LOL Demo by lan 2026


#include "GAS/Ability/BuffSkillBaseAbility.h"

#include "AbilitySystemComponent.h"
#include "GAS/DemoGameplayTags.h"

void UBuffSkillBaseAbility::ApplyGenericBuff(TSubclassOf<UGameplayEffect> EffectClass, float Magnitude, float Duration, FGameplayTag SourceTag)
{
	if (!EffectClass) return;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC) return;

	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	Context.AddSourceObject(this);

	FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(EffectClass, GetAbilityLevel(), Context);
	if (!Spec.IsValid()) return;

	// 参数 1：数值
	Spec.Data->SetSetByCallerMagnitude(FDemoGameplayTags::Get().Data_Magnitude, Magnitude);

	// 参数 2：时长
	Spec.Data->SetDuration(Duration, true);

	// 参数 3：来源标记
	if (SourceTag.IsValid())
	{
		Spec.Data->DynamicGrantedTags.AddTag(SourceTag);
	}

	ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
}

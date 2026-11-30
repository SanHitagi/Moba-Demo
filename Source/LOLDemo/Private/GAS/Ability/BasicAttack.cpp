// LOL Demo by lan 2026


#include "GAS/Ability/BasicAttack.h"

#include "Character/CharacterBase.h"
#include "GAS/DemoAttributeSet.h"

float UBasicAttack::GetAttackSpeedRatio() const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC) return 1.f;

	const float Current = ASC->GetNumericAttribute(UDemoAttributeSet::GetAttackSpeedAttribute());

	return FMath::Clamp(Current / FMath::Max(ReferenceAttackSpeed, 0.01f), 0.2f, 3.f);
}

void UBasicAttack::ApplyAttackSpeedCooldown()
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC) return;

	const TSubclassOf<UGameplayEffect> CooldownGE = GetCooldownGameplayEffect()->GetClass();
	if (!CooldownGE) return;

	const float AS = ASC->GetNumericAttribute(UDemoAttributeSet::GetAttackSpeedAttribute());

	// 攻击间隔 = 1 / 攻速
	const float Cooldown = 1.f / FMath::Clamp(AS, 0.2f, 3.003f);

	FGameplayEffectSpecHandle Spec =MakeOutgoingGameplayEffectSpec(CooldownGE, GetAbilityLevel());

	if (!Spec.IsValid()) return;

	// true = 允许刷新（重复应用时重置时长）
	Spec.Data->SetDuration(Cooldown, true);

	ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
}

UAnimMontage* UBasicAttack::GetBasicAttackMontage() const
{
	if (ACharacterBase* MyChar = Cast<ACharacterBase>(GetAvatarActorFromActorInfo()))
	{
		return MyChar->GetBasicAttackMontage();
	}
	return nullptr;
}

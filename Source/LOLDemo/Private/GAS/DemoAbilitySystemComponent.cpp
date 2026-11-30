// LOL Demo by lan 2026


#include "GAS/DemoAbilitySystemComponent.h"

#include "GAS/DemoGameplayTags.h"
#include "GAS/Ability/DemoGameplayAbility.h"

void UDemoAbilitySystemComponent::SetAbilityActorInfo()
{
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this , &UDemoAbilitySystemComponent::ClientApplyEffects);
}

void UDemoAbilitySystemComponent::AddAbilityToCharacter(const TArray<TSubclassOf<UGameplayAbility>>& Abilities)
{
	for (const TSubclassOf<UGameplayAbility> Ability : Abilities)
	{
		FGameplayAbilitySpec Spec = FGameplayAbilitySpec(Ability , 1);
		//检查是否能转换成自建的GA类
		if (const UDemoGameplayAbility* DemoAbility = Cast<UDemoGameplayAbility>(Spec.Ability))
		{
			//添加GA中的起始Tag并赋予能力
			Spec.DynamicAbilityTags.AddTag(DemoAbility->StartupInputTags);
			GiveAbility(Spec);
		}
	}
	//AbilityGivenDelegate.Broadcast();
}

void UDemoAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	
	ABILITYLIST_SCOPE_LOCK();
	
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			//通知该技能输入被释放，处理激活逻辑
			AbilitySpecInputReleased(AbilitySpec);
			
			// 从实例取 Key，而不是从 Spec 取
			FPredictionKey InstanceKey;
			if (UGameplayAbility* Instance = AbilitySpec.GetPrimaryInstance())
			{
				InstanceKey = Instance->GetCurrentActivationInfo().GetActivationPredictionKey();
			}
			else
			{
				InstanceKey = AbilitySpec.ActivationInfo.GetActivationPredictionKey();
			}
			
			InvokeReplicatedEvent(
				EAbilityGenericReplicatedEvent::InputReleased,
				AbilitySpec.Handle,
				InstanceKey); 
		}
	}
}

void UDemoAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		//查询是否拥有该Tag
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			//通知该技能输入被按下，处理激活逻辑
			AbilitySpecInputPressed(AbilitySpec);
			if (!AbilitySpec.IsActive())
			{
				//激活该技能
				TryActivateAbility(AbilitySpec.Handle);
			}
		}
	}
}

void UDemoAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		//查询是否拥有该Tag
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag) && AbilitySpec.IsActive())
		{
			//通知该技能输入被按下，处理激活逻辑
			AbilitySpecInputPressed(AbilitySpec);
			
			// 从实例取 Key，而不是从 Spec 取
			FPredictionKey InstanceKey;
			if (UGameplayAbility* Instance = AbilitySpec.GetPrimaryInstance())
			{
				InstanceKey = Instance->GetCurrentActivationInfo().GetActivationPredictionKey();
			}
			else
			{
				InstanceKey = AbilitySpec.ActivationInfo.GetActivationPredictionKey();
			}
			
			InvokeReplicatedEvent(
				EAbilityGenericReplicatedEvent::InputPressed,
				AbilitySpec.Handle,
				InstanceKey); 
		}
	}
}

void UDemoAbilitySystemComponent::TryActivateAbilityByInputTag(const FGameplayTag& InputTag, EAbilityCastType CastType)
{
	for (const FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (!Spec.Ability || !Spec.DynamicAbilityTags.HasTagExact(InputTag)) continue;

		const UDemoGameplayAbility* GA = Cast<UDemoGameplayAbility>(Spec.Ability);
		if (GA && GA->GetCastType() == CastType && !Spec.IsActive())
		{
			TryActivateAbility(Spec.Handle);
		}
	}
}

bool UDemoAbilitySystemComponent::HasAbilityWithCastType(FGameplayTag InputTag, EAbilityCastType CastType)
{
	for (const FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (!Spec.Ability || !Spec.DynamicAbilityTags.HasTagExact(InputTag)) continue;

		const UDemoGameplayAbility* GA = Cast<UDemoGameplayAbility>(Spec.Ability);
		if (GA && GA->GetCastType() == CastType) return true;
	}
	return false;
}

bool UDemoAbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag AbilityTag)
{
	for (const FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (Spec.Ability && Spec.Ability->AbilityTags.HasTag(AbilityTag) && !Spec.IsActive())
		{
			return TryActivateAbility(Spec.Handle);
		}
	}
	return false;
}
void UDemoAbilitySystemComponent::SetAttackTarget(AActor* Target)
{
	if (Target) AttackTarget = Target;
}

AActor* UDemoAbilitySystemComponent::GetAttackTarget()
{
	return AttackTarget;
}


float UDemoAbilitySystemComponent::GetCooldownRemainingByTag(FGameplayTag CooldownTag) const
{
	if (!CooldownTag.IsValid()) return 0.f;

	const FGameplayTagContainer Tags(CooldownTag);
	const FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(Tags);

	const TArray<FActiveGameplayEffectHandle> Handles = GetActiveEffects(Query);
	if (Handles.Num() == 0) return 0.f;

	const FActiveGameplayEffect* Active = GetActiveGameplayEffect(Handles[0]);
	if (!Active) return 0.f;

	const float WorldTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	return FMath::Max(0.f, Active->GetTimeRemaining(WorldTime));
}

float UDemoAbilitySystemComponent::GetCooldownPercentByTag(FGameplayTag CooldownTag) const
{
	if (!CooldownTag.IsValid()) return 0.f;

	const FGameplayTagContainer Tags(CooldownTag);
	const FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyEffectTags(Tags);

	const TArray<FActiveGameplayEffectHandle> Handles = GetActiveEffects(Query);
	if (Handles.Num() == 0) return 0.f;

	const FActiveGameplayEffect* Active = GetActiveGameplayEffect(Handles[0]);
	if (!Active) return 0.f;

	const float WorldTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	const float Remaining = FMath::Max(0.f, Active->GetTimeRemaining(WorldTime));
	const float Total = Active->GetDuration();

	if (Total <= 0.f) return 0.f;
	return FMath::Clamp(Remaining / Total, 0.f, 1.f);
}

void UDemoAbilitySystemComponent::ClientApplyEffects_Implementation(UAbilitySystemComponent* ASC,
                                                                    const FGameplayEffectSpec& Spec, FActiveGameplayEffectHandle Handle)
{
	//获取并记录Tags
	FGameplayTagContainer TagContainer;
	Spec.GetAllAssetTags(TagContainer);
	//EffectAssetTagsDelegate.Broadcast(TagContainer);
}

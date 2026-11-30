// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GAS/Ability/DemoGameplayAbility.h"
#include "BuffSkillBaseAbility.generated.h"

UCLASS()
class LOLDEMO_API UBuffSkillBaseAbility : public UDemoGameplayAbility
{
	GENERATED_BODY()
public:
	// DemoGameplayAbility.h
	UFUNCTION(BlueprintCallable, Category = "Ability")
	void ApplyGenericBuff(
		TSubclassOf<UGameplayEffect> EffectClass,
		float Magnitude,
		float Duration,
		FGameplayTag SourceTag);
};

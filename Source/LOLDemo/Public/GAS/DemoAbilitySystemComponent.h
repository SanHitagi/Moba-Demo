// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "DemoAbilitySystemComponent.generated.h"

enum class EAbilityCastType : uint8;
/**
 * 
 */
UCLASS()
class LOLDEMO_API UDemoAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	void SetAbilityActorInfo();
	
	void AddAbilityToCharacter(const TArray<TSubclassOf<UGameplayAbility>>& Abilities);
	
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
	void AbilityInputTagHeld(const FGameplayTag& InputTag);
	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	
	void TryActivateAbilityByInputTag(const FGameplayTag& InputTag, EAbilityCastType CastType);
	bool HasAbilityWithCastType(FGameplayTag InputTag, EAbilityCastType CastType);
	
	bool TryActivateAbilityByTag(FGameplayTag AbilityTag);
	
	void SetAttackTarget(AActor* Target);
	AActor* GetAttackTarget();
	
	/** 返回冷却剩余秒数（0 = 无冷却） */
	UFUNCTION(BlueprintCallable, Category = "Cooldown")
	float GetCooldownRemainingByTag(FGameplayTag CooldownTag) const;

	/** 返回 0~1 的冷却进度（1 = 刚进入冷却，0 = 已完成） */
	UFUNCTION(BlueprintCallable, Category = "Cooldown")
	float GetCooldownPercentByTag(FGameplayTag CooldownTag) const;
	
protected:
	//RPC
	UFUNCTION(Client , Reliable)
	void ClientApplyEffects(UAbilitySystemComponent* ASC , const FGameplayEffectSpec& Spec , FActiveGameplayEffectHandle Handle);
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AActor> AttackTarget;
};

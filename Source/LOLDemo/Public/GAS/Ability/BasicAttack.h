// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GAS/Ability/DamageSkillBaseAbility.h"
#include "BasicAttack.generated.h"

UCLASS()
class LOLDEMO_API UBasicAttack : public UDamageSkillBaseAbility
{
	GENERATED_BODY()
public:
	/** 动画设计时的基础攻速。PlayRate = 当前攻速 / 这个值 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
	float ReferenceAttackSpeed = 0.625f;

	/** 返回当前攻速相对基础攻速的比例 */
	UFUNCTION(BlueprintPure, Category = "Animation")
	float GetAttackSpeedRatio() const;
	
	/** 用当前攻速算出攻击间隔，手动起冷却 */
	UFUNCTION(BlueprintCallable, Category = "Animation")
	void ApplyAttackSpeedCooldown();
	
	UFUNCTION(BlueprintPure, Category = "Animation")
	UAnimMontage* GetBasicAttackMontage() const;
};

// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GAS/Ability/DemoGameplayAbility.h"
#include "ProjectileSkillAbility.generated.h"

class ADemoProjectileBase;

UCLASS()
class LOLDEMO_API UProjectileSkillAbility : public UDemoGameplayAbility
{
	GENERATED_BODY()
protected:
	// ── 投射物 ──
	UPROPERTY(EditDefaultsOnly, Category = "Ability | Projectile")
	TSubclassOf<ADemoProjectileBase> ProjectileClass;

	/** 生成投射物用的插槽名（挂在 SkeletalMesh 上） */
	UPROPERTY(EditDefaultsOnly, Category = "Ability | Projectile")
	FName ProjectileSocketName = FName("range attack socket");

	/** 是否追踪目标 */
	UPROPERTY(EditDefaultsOnly, Category = "Ability | Projectile")
	bool bProjectileHoming = true;

	/** 命中后穿透 */
	UPROPERTY(EditDefaultsOnly, Category = "Ability | Projectile")
	bool bProjectilePiercing = false;
	
	// ── 伤害参数 ──
	UPROPERTY(EditDefaultsOnly, Category = "Ability | Damage")
	float BaseDamage = 0.f;

	UPROPERTY(EditDefaultsOnly, Category = "Ability | Damage")
	float ADScaling = 1.f;

	UPROPERTY(EditDefaultsOnly, Category = "Ability | Damage")
	float APScaling = 0.f;

	UPROPERTY(EditDefaultsOnly, Category = "Ability | Damage")
	FGameplayTag DamageType;

	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
};

// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ProjectileTypes.generated.h"

class UGameplayEffect;

USTRUCT(BlueprintType)
struct FProjectileParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float BaseDamage = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float ADScaling = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float APScaling = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	FGameplayTag DamageType;

	/** 攻击者（用于伤害归属和飘字） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	TObjectPtr<AActor> Instigator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	/** 追踪目标；nullptr = 直线飞行（非指向性） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Behavior")
	TObjectPtr<AActor> HomingTarget;

	/** 命中后穿透继续飞 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Behavior")
	bool bPiercing = false;
};
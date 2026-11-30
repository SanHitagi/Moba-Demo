// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "DemoGameplayAbility.generated.h"

UENUM(BlueprintType)
enum class EAbilityCastType : uint8
{
	Instant,      // 按下即激活，不等走位（自身 buff、无目标技能）
	Targeted,     // 指向性，超出范围先接近（攻击类）
};

UCLASS()
class LOLDEMO_API UDemoGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditDefaultsOnly , Category = "Skill Ability")
	FGameplayTag StartupInputTags;
	
	UPROPERTY(EditDefaultsOnly , Category = "Skill Ability")
	FGameplayTag CooldownTag;
	
	FGameplayTagContainer StartupInputTagsContainer;
	
	UDemoGameplayAbility();
	
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, 
		FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
	
	EAbilityCastType GetCastType() const { return CastType; }
	float GetCastRange() const { return CastRange; }
	
	UTexture2D* GetIcon() const { return Icon; }
	
protected:
	float GetManaCost(const int32 AbilityLevel = 1) const;
	float GetCooldown(const int32 AbilityLevel = 1) const;
	
	bool IsSkillBlocked() const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Skill Ability")
	EAbilityCastType CastType = EAbilityCastType::Instant;

	UPROPERTY(EditDefaultsOnly, Category = "Skill Ability")
	float CastRange = 200.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill Ability")
	TObjectPtr<UTexture2D> Icon;
};

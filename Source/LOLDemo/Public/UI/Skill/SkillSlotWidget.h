// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "SkillSlotWidget.generated.h"

class UGameplayAbility;
class UAbilitySystemComponent;
class UTextBlock;
class UBorder;
class UImage;

UCLASS()
class LOLDEMO_API USkillSlotWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	FGameplayTag CooldownTag;              // Cooldown.Q

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UGameplayAbility> AbilityClass;   // 只用来读图标

	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitSlot(UAbilitySystemComponent* InASC, TSubclassOf<UGameplayAbility> InAbilityClass);

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Icon;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> DimMask;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CooldownText;

	float RefreshAccumulator = 0.f;
	
	TObjectPtr<UAbilitySystemComponent> ASC;
};

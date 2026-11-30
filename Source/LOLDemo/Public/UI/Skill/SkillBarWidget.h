// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SkillBarWidget.generated.h"

class UAbilitySystemComponent;
class UGameplayAbility;
class UHorizontalBox;
class USkillSlotWidget;

UCLASS()
class LOLDEMO_API USkillBarWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void InitBar(UAbilitySystemComponent* InASC);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> SlotContainer;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<USkillSlotWidget> SlotWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TArray<TSubclassOf<UGameplayAbility>> SkillAbilities;
};

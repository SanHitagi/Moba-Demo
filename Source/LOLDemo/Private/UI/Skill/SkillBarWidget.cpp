// LOL Demo by lan 2026


#include "UI/Skill/SkillBarWidget.h"

#include "AbilitySystemComponent.h"
#include "Character/PlayerBase.h"
#include "Components/HorizontalBox.h"
#include "GAS/Ability/DemoGameplayAbility.h"
#include "UI/Skill/SkillSlotWidget.h"

void USkillBarWidget::InitBar(UAbilitySystemComponent* InASC)
{
	if (!InASC || !SlotWidgetClass || !SlotContainer) return;

	SlotContainer->ClearChildren();
	
	if (APlayerBase* MyPlayer = Cast<APlayerBase>(InASC->GetAvatarActor()))
	{
		SkillAbilities = MyPlayer->GetSkillBarAbilities();
	}

	for (const TSubclassOf<UGameplayAbility>& AbilityClass : SkillAbilities)
	{
		USkillSlotWidget* SkillSlot = CreateWidget<USkillSlotWidget>(this, SlotWidgetClass);
		if (!SkillSlot) continue;

		SkillSlot->InitSlot(InASC, AbilityClass);
		SlotContainer->AddChildToHorizontalBox(SkillSlot);
	}
}

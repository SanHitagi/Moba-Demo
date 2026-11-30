// LOL Demo by lan 2026


#include "UI/Skill/SkillSlotWidget.h"

#include "AbilitySystemComponent.h"
#include "Components/Border.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GAS/DemoAbilitySystemComponent.h"
#include "GAS/Ability/DemoGameplayAbility.h"

struct FGameplayAbilitySpec;

void USkillSlotWidget::InitSlot(UAbilitySystemComponent* InASC, TSubclassOf<UGameplayAbility> InAbilityClass)
{
	ASC = InASC;
	AbilityClass = InAbilityClass;

	// 从 GA 的 SkillAbility 读图标
	if (AbilityClass && Icon)
	{
		if (const UDemoGameplayAbility* SkillAbility =Cast<UDemoGameplayAbility>(AbilityClass->GetDefaultObject()))
		{
			if (SkillAbility->GetIcon())
			{
				Icon->SetBrushFromTexture(SkillAbility->GetIcon());
			}
			CooldownTag = SkillAbility->CooldownTag;
		}
	}

	// 初始状态：可用
	if (DimMask)      DimMask->SetVisibility(ESlateVisibility::Collapsed);
	if (CooldownText) CooldownText->SetVisibility(ESlateVisibility::Collapsed);
}

void USkillSlotWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	RefreshAccumulator += InDeltaTime;
	if (RefreshAccumulator < 0.1f) return;
	RefreshAccumulator = 0.f;

	// ★ 换成按 Tag 查
	float Remaining = 0.f;

	if (UDemoAbilitySystemComponent* DemoASC = Cast<UDemoAbilitySystemComponent>(ASC.Get()))
	{
		Remaining = DemoASC->GetCooldownRemainingByTag(CooldownTag);
	}

	const bool bOnCooldown = Remaining > 0.01f;

	if (DimMask)
		DimMask->SetVisibility(bOnCooldown ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);

	if (CooldownText)
	{
		CooldownText->SetVisibility(bOnCooldown ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
		if (bOnCooldown)
		{
			CooldownText->SetText(FText::AsNumber(FMath::CeilToInt(Remaining)));
		}
	}
}

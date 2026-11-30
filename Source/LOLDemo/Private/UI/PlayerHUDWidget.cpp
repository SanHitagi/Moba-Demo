// LOL Demo by lan 2026


#include "UI/PlayerHUDWidget.h"

#include "GAS/DemoAttributeSet.h"
#include "Player/DemoPlayerState.h"
#include "UI/ItemsUserWidget.h"
#include "UI/PlayerHealthBarWidget.h"
#include "UI/Attribute/AttributePanelWidget.h"
#include "UI/Shop/ShopWidget.h"
#include "UI/Skill/SkillBarWidget.h"


void UPlayerHUDWidget::SetAbilitySystemComponent(UAbilitySystemComponent* InASC)
{
	if (!InASC) return;
	ASC = InASC;

	ASC->GetGameplayAttributeValueChangeDelegate(UDemoAttributeSet::GetHealthAttribute()).AddUObject(this, &UPlayerHUDWidget::OnHealthChanged);

	ASC->GetGameplayAttributeValueChangeDelegate(UDemoAttributeSet::GetMaxHealthAttribute()).AddUObject(this, &UPlayerHUDWidget::OnMaxHealthChanged);

	RefreshHealthBar();      // ★ 初始刷一次（委托不响应初始值）
	
	if (SkillBarWidget)
	{
		SkillBarWidget->InitBar(InASC);
	}
	
	if (ItemBar)
	{
		if (ADemoPlayerState* PS = GetOwningPlayerState<ADemoPlayerState>())
		{
			ItemBar->InitItemsBar(PS, this);
		}
	}
	
	if (ShopWidget)
	{
		if (ADemoPlayerState* PS = GetOwningPlayerState<ADemoPlayerState>())
		{
			ShopWidget->InitShop(PS, PS->GetItemCatalog());
			ShopWidget->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
	
	
	if (StatsPanel)
	{
		StatsPanel->InitStats(InASC);
		StatsPanel->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UPlayerHUDWidget::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	RefreshHealthBar();
}

void UPlayerHUDWidget::OnMaxHealthChanged(const FOnAttributeChangeData& Data)
{
	RefreshHealthBar();
}

void UPlayerHUDWidget::RefreshHealthBar()
{
	if (!ASC.IsValid() || !HealthBarWidget) return;

	const float Health    = ASC->GetNumericAttribute(UDemoAttributeSet::GetHealthAttribute());
	const float MaxHealth = ASC->GetNumericAttribute(UDemoAttributeSet::GetMaxHealthAttribute());

	HealthBarWidget->SetHealth(Health, MaxHealth);
}

void UPlayerHUDWidget::ToggleShop()
{
	if (!ShopWidget) return;

	const bool bVisible = (ShopWidget->GetVisibility() != ESlateVisibility::Collapsed);

	ShopWidget->SetVisibility(bVisible ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
}

void UPlayerHUDWidget::ToggleStatsPanel()
{
	if (!StatsPanel) return;

	const bool bVisible = (StatsPanel->GetVisibility() != ESlateVisibility::Collapsed);
	
	StatsPanel->SetVisibility(bVisible ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
}

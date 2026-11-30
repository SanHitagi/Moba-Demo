// LOL Demo by lan 2026


#include "UI/Attribute/AttributePanelWidget.h"

#include "AttributeSet.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "GAS/DemoAttributeSet.h"
#include "UI/Attribute/AttributeRowWidget.h"

void UAttributePanelWidget::InitStats(UAbilitySystemComponent* InASC)
{
	if (!InASC || !StatList || !StatRowClass) return;

	CachedASC = InASC;

	StatList->ClearChildren();
	Rows.Reset();

	const TArray<FGameplayAttribute> Attributes = UDemoAttributeSet::GetAllAttributes();

	for (const FGameplayAttribute& Attr : Attributes)
	{
		UAttributeRowWidget* Row = CreateWidget<UAttributeRowWidget>(this, StatRowClass);
		if (!Row) continue;

		Row->SetupRow(Attr);

		if (UVerticalBoxSlot* AttributeRow = StatList->AddChildToVerticalBox(Row))
		{
			AttributeRow->SetPadding(FMargin(0.f, 2.f));
		}

		Rows.Add(Row);
		
		// ★ 绑定这个属性的变化
		InASC->GetGameplayAttributeValueChangeDelegate(Attr).AddUObject(this, &UAttributePanelWidget::OnAttributeChange);

		// ★ 补查：绑定后立刻拉一次当前值
		Row->RefreshValue(InASC->GetNumericAttribute(Attr));
	}

	RefreshAll();
}

void UAttributePanelWidget::RefreshAll()
{
	UAbilitySystemComponent* ASC = CachedASC.Get();
	if (!ASC) return;

	for (UAttributeRowWidget* Row : Rows)   // 注意类型写对
	{
		if (!Row) continue;
		
		const float Value = ASC->GetNumericAttribute(Row->GetAttribute());
		Row->RefreshValue(Value);
	}
}

void UAttributePanelWidget::OnAttributeChange(const FOnAttributeChangeData& Data)
{
	// FOnAttributeChangeData 自带 Attribute 字段，能直接对上
	for (UAttributeRowWidget* Row : Rows)
	{
		if (Row && Row->GetAttribute() == Data.Attribute)
		{
			Row->RefreshValue(Data.NewValue);
			return;
		}
	}
}


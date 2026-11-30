// LOL Demo by lan 2026


#include "UI/Attribute/AttributeRowWidget.h"

#include "Components/TextBlock.h"

void UAttributeRowWidget::SetupRow(const FGameplayAttribute& InAttribute)
{
	CachedAttribute = InAttribute;

	if (NameText)
	{
		// 属性名去掉 "Attribute" 后缀更整洁（可选）
		NameText->SetText(FText::FromString(InAttribute.GetName()));
	}
}

void UAttributeRowWidget::RefreshValue(float Value)
{
	if (!ValueText) return;

	const FString Name = CachedAttribute.GetName();

	// ★ 百分比类属性：显示成 "25%"
	const bool bIsPercent =
		Name.Contains(TEXT("Chance")) ||
		Name.Contains(TEXT("Reduction")) ||
		Name.Contains(TEXT("Multiplier")) ||
		Name.Contains(TEXT("Scaling"));

	FString Display;

	if (bIsPercent)
	{
		Display = FString::Printf(TEXT("%.0f%%"), Value * 100.f);
	}
	else if (FMath::IsNearlyEqual(Value, FMath::RoundToFloat(Value)))
	{
		Display = FString::Printf(TEXT("%.0f"), Value);     // 整数不显示小数
	}
	else
	{
		Display = FString::Printf(TEXT("%.1f"), Value);
	}

	ValueText->SetText(FText::FromString(Display));
}

FGameplayAttribute UAttributeRowWidget::GetAttribute()
{
	return CachedAttribute;
}

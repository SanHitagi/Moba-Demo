// LOL Demo by lan 2026


#include "UI/PlayerHealthBarWidget.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UPlayerHealthBarWidget::SetHealth(float CurrentHealth, float MaxHealth)
{
	if (HealthBar)
		HealthBar->SetPercent(MaxHealth > 0.f ? CurrentHealth / MaxHealth : 0.f);

	if (HealthText)
		HealthText->SetText(FText::AsNumber(FMath::RoundToInt(CurrentHealth)));

	if (MaxHealthText)
		MaxHealthText->SetText(FText::FromString(
			FString::Printf(TEXT("/ %d"), FMath::RoundToInt(MaxHealth))));
}

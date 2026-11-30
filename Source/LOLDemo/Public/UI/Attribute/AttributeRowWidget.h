// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "AttributeRowWidget.generated.h"

class UTextBlock;

UCLASS()
class LOLDEMO_API UAttributeRowWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetupRow(const FGameplayAttribute& InAttribute);

	void RefreshValue(float Value);
	
	FGameplayAttribute GetAttribute();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ValueText;

	FGameplayAttribute CachedAttribute;
};

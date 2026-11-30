// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AttributePanelWidget.generated.h"

struct FOnAttributeChangeData;
class UAbilitySystemComponent;
class UVerticalBox;
class UAttributeRowWidget;

UCLASS()
class LOLDEMO_API UAttributePanelWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void InitStats(UAbilitySystemComponent* InASC);
	void RefreshAll();
	void OnAttributeChange(const FOnAttributeChangeData& Data);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> StatList;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UAttributeRowWidget> StatRowClass;

private:
	UPROPERTY()
	TArray<TObjectPtr<UAttributeRowWidget>> Rows;

	TWeakObjectPtr<UAbilitySystemComponent> CachedASC;
};

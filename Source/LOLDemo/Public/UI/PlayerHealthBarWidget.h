// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "UI/DemoUserWidget.h"
#include "PlayerHealthBarWidget.generated.h"

struct FOnAttributeChangeData;
class UAbilitySystemComponent;
class UTextBlock;
class UProgressBar;

UCLASS()
class LOLDEMO_API UPlayerHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Health")
	void SetHealth(float CurrentHealth, float MaxHealth);
protected:
	

	// ★ 名字必须和蓝图里的控件名完全一致
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> HealthText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MaxHealthText;
	
};

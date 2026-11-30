// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "UI/DemoUserWidget.h"
#include "PlayerHUDWidget.generated.h"

class UAttributePanelWidget;
class UShopWidget;
class UItemsUserWidget;
class USkillBarWidget;
class UPlayerHealthBarWidget;
struct FOnAttributeChangeData;
class UAbilitySystemComponent;

UCLASS()
class LOLDEMO_API UPlayerHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetAbilitySystemComponent(UAbilitySystemComponent* InASC);
	
	void OnHealthChanged(const FOnAttributeChangeData& Data);
	void OnMaxHealthChanged(const FOnAttributeChangeData& Data);
	void RefreshHealthBar();
	
	UFUNCTION(BlueprintCallable)
	void ToggleShop();
	
	UFUNCTION(BlueprintCallable)
	void ToggleStatsPanel();
	
protected:
	// PlayerHUDWidget.h
	UPROPERTY(EditDefaultsOnly, meta = (BindWidget))
	TObjectPtr<UPlayerHealthBarWidget> HealthBarWidget;    // ← 类型变了
	
	UPROPERTY(EditDefaultsOnly, meta = (BindWidget))
	TObjectPtr<USkillBarWidget> SkillBarWidget;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UItemsUserWidget> ItemBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UShopWidget> ShopWidget;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UAttributePanelWidget> StatsPanel;
	
	TWeakObjectPtr<UAbilitySystemComponent> ASC;
	
};

// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemsUserWidget.generated.h"

class UPlayerHUDWidget;
class UWrapBox;
class UItemSlotWidget;
class UTextBlock;
class UButton;
class UHorizontalBox;
class ADemoPlayerState;
/**
 * 
 */
UCLASS()
class LOLDEMO_API UItemsUserWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void InitItemsBar(ADemoPlayerState* InPlayerState, UPlayerHUDWidget* InOwnerHUD);

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnItemChanged();
	UFUNCTION()
	void OnGoldButtonClicked();
	
	void RefreshSlots();
	void RefreshGold();

	// ── BindWidget ──
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> SlotContainer;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ShopButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;
	
	TWeakObjectPtr<ADemoPlayerState> CachedPlayerState;
	
	TWeakObjectPtr<UPlayerHUDWidget> OwnerHUD;
};

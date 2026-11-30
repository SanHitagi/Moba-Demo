// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopWidget.generated.h"

class UShopSlotWidget;
class UButton;
class UTextBlock;
class UWrapBox;
class UItemDataBase;
class ADemoPlayerState;

UCLASS()
class LOLDEMO_API UShopWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void InitShop(ADemoPlayerState* InPlayerState, UItemDataBase* InCatalog);
	
	void RequestPurchase(FName ItemId) const;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UFUNCTION()
	void OnInventoryChanged();

	UFUNCTION()
	void OnCloseClicked();
	
	void BuildItemList();
	
	void RefreshGold();
	
	void RefreshItemStates();
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> ItemList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	UPROPERTY(EditDefaultsOnly, Category = "Shop")
	TSubclassOf<UShopSlotWidget> ShopSlotWidgetClass;

private:
	UPROPERTY()
	TArray<TObjectPtr<UShopSlotWidget>> ItemWidgets;

	TWeakObjectPtr<ADemoPlayerState> CachedPlayerState;
	
	TWeakObjectPtr<UItemDataBase> CachedCatalog;
};

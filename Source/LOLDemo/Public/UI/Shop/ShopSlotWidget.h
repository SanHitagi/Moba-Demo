// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopSlotWidget.generated.h"

struct FDemoItemData;
class UButton;
class UImage;
class UTextBlock;
class UShopWidget;

UCLASS()
class LOLDEMO_API UShopSlotWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void SetupItem(const FDemoItemData* Item, UShopWidget* InOwnerShop);
	void RefreshState(int32 CurrentGold, bool bSlotsFull);
	void ApplyIconStyle(const FSlateBrush& Brush);

	FName GetItemId() const { return CachedItemId; }

protected:
	UFUNCTION()
	void OnBuyClicked();
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ItemButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PriceText;
	
	FName CachedItemId;
	int32 CachedPrice = 0;
	FSlateBrush IconBrush;

	TWeakObjectPtr<UShopWidget> OwnerShop;
};

// LOL Demo by lan 2026


#include "UI/Shop/ShopSlotWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Item/ItemDataBase.h"
#include "UI/Shop/ShopWidget.h"

void UShopSlotWidget::SetupItem(const FDemoItemData* Item, UShopWidget* InOwnerShop)
{
	OwnerShop = InOwnerShop;

	if (!Item) return;

	CachedItemId = Item->ItemId;
	CachedPrice = Item->Price;
	
	if (Item->Icon)
	{
		IconBrush = FSlateBrush();
		IconBrush.SetResourceObject(Item->Icon);

		ApplyIconStyle(IconBrush);
	}

	if (PriceText)
	{
		PriceText->SetText(FText::AsNumber(Item->Price));
	}

	if (ItemButton)
	{
		ItemButton->OnClicked.AddUniqueDynamic(this, &UShopSlotWidget::OnBuyClicked);
	}
}

void UShopSlotWidget::RefreshState(int32 CurrentGold, bool bSlotsFull)
{
	const bool bCanBuy = !bSlotsFull && (CurrentGold >= CachedPrice);

	if (!bCanBuy)
	{
		IconBrush.TintColor = FSlateColor(FLinearColor(0.35f, 0.35f, 0.35f, 1.f));
	}
	
	// ② 价格也变灰
	if (PriceText)
	{
		PriceText->SetColorAndOpacity(FSlateColor(bCanBuy ? FLinearColor::White : FLinearColor(0.5f, 0.5f, 0.5f)));
	}

	// ③ 不可买时禁用按钮（避免点击后走到服务器被拒）
	if (ItemButton)
	{
		ItemButton->SetIsEnabled(bCanBuy);
	}
}

void UShopSlotWidget::ApplyIconStyle(const FSlateBrush& Brush)
{
	if (!ItemButton) return;

	FButtonStyle Style = ItemButton->GetStyle();   // 保留蓝图里配的 Padding 等

	Style.SetNormal(Brush);
	Style.SetHovered(Brush);
	Style.SetPressed(Brush);
	Style.SetDisabled(Brush);

	ItemButton->SetStyle(Style);
}

void UShopSlotWidget::OnBuyClicked()
{
	if (const UShopWidget* Shop = OwnerShop.Get())
	{
		Shop->RequestPurchase(CachedItemId);
	}
}

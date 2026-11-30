// LOL Demo by lan 2026


#include "UI/Shop/ShopWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "Item/ItemDataBase.h"
#include "Player/DemoPlayerController.h"
#include "Player/DemoPlayerState.h"
#include "UI/Shop/ShopSlotWidget.h"

class ADemoPlayerController;

void UShopWidget::InitShop(ADemoPlayerState* InPlayerState, UItemDataBase* InCatalog)
{
	if (!InPlayerState || !InCatalog) return;

	// 解绑旧的（防止重复 Init 导致多次回调）
	if (CachedPlayerState.IsValid())
	{
		CachedPlayerState->OwnedItemsChangedDelegate.RemoveAll(this);
	}

	CachedPlayerState = InPlayerState;
	CachedCatalog = InCatalog;
	
	InPlayerState->OwnedItemsChangedDelegate.AddUObject(this, &UShopWidget::OnInventoryChanged);
	
	BuildItemList();
	OnInventoryChanged();
}

void UShopWidget::RequestPurchase(FName ItemId) const
{
	if (ItemId.IsNone()) return;

	if (ADemoPlayerController* PC = Cast<ADemoPlayerController>(GetOwningPlayer()))
	{
		PC->ServerPurchaseItem(ItemId);
	}
}

void UShopWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (CloseButton)
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &UShopWidget::OnCloseClicked);
	}
}

void UShopWidget::NativeDestruct()
{
	if (CachedPlayerState.IsValid())
	{
		CachedPlayerState->OwnedItemsChangedDelegate.RemoveAll(this);
	}
	Super::NativeDestruct();
}

void UShopWidget::OnInventoryChanged()
{
	RefreshGold();
	RefreshItemStates();
}

void UShopWidget::OnCloseClicked()
{
	SetVisibility(ESlateVisibility::Collapsed);
}

void UShopWidget::BuildItemList()
{
	if (!ItemList || !ShopSlotWidgetClass || !CachedCatalog.IsValid()) return;

	ItemList->ClearChildren();
	ItemWidgets.Reset();

	for (const FDemoItemData& ItemData : CachedCatalog->ItemsData)
	{
		if (ItemData.ItemId.IsNone()) continue;

		UShopSlotWidget* Cell = CreateWidget<UShopSlotWidget>(this, ShopSlotWidgetClass);
		
		if (!Cell) continue;

		Cell->SetupItem(&ItemData, this);

		ItemList->AddChildToWrapBox(Cell);
		
		ItemWidgets.Add(Cell);
	}
}

void UShopWidget::RefreshGold()
{
	if (!GoldText) return;

	ADemoPlayerState* PS = CachedPlayerState.Get();
	if (!PS) return;

	GoldText->SetText(FText::AsNumber(PS->GetGold()));
}

void UShopWidget::RefreshItemStates()
{
	ADemoPlayerState* PS = CachedPlayerState.Get();
	if (!PS) return;

	const int32 CurrentGold = PS->GetGold();
	const bool bSlotsFull = (PS->GetOwnedItems().Num() >= PS->GetMaxItemNum());

	for (UShopSlotWidget* Cell : ItemWidgets)
	{
		if (Cell)
		{
			Cell->RefreshState(CurrentGold, bSlotsFull);
		}
	}
}

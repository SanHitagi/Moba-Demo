// LOL Demo by lan 2026


#include "UI/ItemsUserWidget.h"

#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/WrapBox.h"
#include "Item/ItemDataBase.h"
#include "Player/DemoPlayerController.h"
#include "Player/DemoPlayerState.h"
#include "UI/ItemSlotWidget.h"
#include "UI/PlayerHUDWidget.h"

void UItemsUserWidget::InitItemsBar(ADemoPlayerState* InPlayerState, UPlayerHUDWidget* InOwnerHUD)
{
	if (!InPlayerState || !InOwnerHUD) return;
	OwnerHUD = InOwnerHUD;
	// 解绑旧的
	if (CachedPlayerState.IsValid())
	{
		CachedPlayerState->OwnedItemsChangedDelegate.RemoveAll(this);
	}
	CachedPlayerState = InPlayerState;
	InPlayerState->OwnedItemsChangedDelegate.AddUObject(this, &UItemsUserWidget::OnItemChanged);
	OnItemChanged();
}

void UItemsUserWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// 绑定商店按钮
	if (ShopButton) ShopButton->OnClicked.AddDynamic(this, &UItemsUserWidget::OnGoldButtonClicked);

	// 如果 PlayerState 已经绑过，立刻刷一次（NativeConstruct 可能被多次调用）
	if (CachedPlayerState.IsValid()) OnItemChanged();
}

void UItemsUserWidget::OnItemChanged()
{
	RefreshSlots();
	RefreshGold();
}

void UItemsUserWidget::OnGoldButtonClicked()
{
	if (UPlayerHUDWidget* HUD = OwnerHUD.Get())
	{
		HUD->ToggleShop();
	}
}

void UItemsUserWidget::RefreshSlots()
{
	if (!SlotContainer) return;

	ADemoPlayerState* PS = CachedPlayerState.Get();
	
	const int32 SlotNum = SlotContainer->GetChildrenCount();

	for (int32 i = 0; i < SlotNum; ++i)
	{
		UItemSlotWidget* ItemSlot = Cast<UItemSlotWidget>(SlotContainer->GetChildAt(i));
		if (!ItemSlot) continue;

		if (PS && PS->GetItemCatalog() && PS->GetOwnedItems().IsValidIndex(i))
		{
			ItemSlot->SetItem(PS->GetItemCatalog()->FindItem(PS->GetOwnedItems()[i]));
		}
		else
		{
			ItemSlot->SetItem(nullptr);
		}
	}
}


void UItemsUserWidget::RefreshGold()
{
	if (!GoldText) return;

	ADemoPlayerState* PS = CachedPlayerState.Get();
	if (!PS) return;

	GoldText->SetText(FText::AsNumber(PS->GetGold()));
}


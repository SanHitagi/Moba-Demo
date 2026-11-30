// LOL Demo by lan 2026


#include "UI/ItemSlotWidget.h"

#include "Components/Image.h"
#include "Item/ItemDataBase.h"
#include "Player/DemoPlayerController.h"

void UItemSlotWidget::SetItem(const FDemoItemData* Item)
{
	if (!ItemIcon) return;

	if (Item && Item->Icon)
	{
		CurrentItemId = Item->ItemId;
		ItemIcon->SetBrushFromTexture(Item->Icon);
		ItemIcon->SetVisibility(ESlateVisibility::HitTestInvisible);
		ItemIcon->SetToolTipText(Item->DisplayName);
	}
	else
	{
		// 空槽：隐藏图标，只留边框
		ItemIcon->SetVisibility(ESlateVisibility::Collapsed);
		ItemIcon->SetToolTipText(FText::GetEmpty());
	}
}

FReply UItemSlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// ★ 右键：卖出
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		if (!CurrentItemId.IsNone())
		{
			if (ADemoPlayerController* PC = Cast<ADemoPlayerController>(GetOwningPlayer()))
			{
				PC->ServerSellItem(CurrentItemId);
			}
			return FReply::Handled();
		}
	}

	// ★ 其他按键：不处理，让事件继续冒泡到游戏（左键走位不受影响）
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

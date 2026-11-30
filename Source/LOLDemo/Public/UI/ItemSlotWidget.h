// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemSlotWidget.generated.h"

class UBorder;
class UImage;
struct FDemoItemData;

UCLASS()
class LOLDEMO_API UItemSlotWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetItem(const FDemoItemData* Item);
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> ItemIcon;
	
	UPROPERTY()
	FName CurrentItemId;
};

// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataBase.generated.h"

class UGameplayEffect;

USTRUCT(BlueprintType)
struct FDemoItemData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FName ItemId;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	int32 Price;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	TArray<TSubclassOf<UGameplayEffect>> StatEffects;
};

UCLASS()
class LOLDEMO_API UItemDataBase : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere , BlueprintReadOnly)
	TArray<FDemoItemData> ItemsData;
	
	const FDemoItemData* FindItem(FName ItemId) const
	{
		return ItemsData.FindByPredicate([ItemId](const FDemoItemData& Data) { return Data.ItemId == ItemId; });
	}
};

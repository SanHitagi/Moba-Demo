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
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FName ItemId;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	int32 Price;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	TArray<TSubclassOf<UGameplayEffect>> StatEffects;
};

UCLASS()
class LOLDEMO_API UItemDataBase : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly , BlueprintReadOnly)
	TArray<FDemoItemData> ItemsData;
	
	const FDemoItemData* FindItem(FName ItemId) const
	{
		return ItemsData.FindByPredicate([ItemId](const FDemoItemData& Data) { return Data.ItemId == ItemId; });
	}
};

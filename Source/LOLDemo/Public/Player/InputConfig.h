// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "InputConfig.generated.h"


USTRUCT(BlueprintType)
struct FDemoInputAction
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly)
	const class UInputAction* InputAction;
	
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag InputTag;
	
};

UCLASS()
class LOLDEMO_API UInputConfig : public UDataAsset
{
	GENERATED_BODY()
	
public:
	const UInputAction* FindInputActionForTag(const FGameplayTag& Tag , bool bLogNotFound = false) const;
	
	UPROPERTY(EditDefaultsOnly , BlueprintReadOnly)
	TArray<FDemoInputAction> InputActions;
};

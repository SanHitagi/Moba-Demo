// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "FloatingTextWidgetComponent.generated.h"

UCLASS()
class LOLDEMO_API UFloatingTextWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetFloatingDamageText(float Damage, bool bIsCritical,FGameplayTag DamageType); 
};

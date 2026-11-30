// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/Interface.h"
#include "CombatInterface.generated.h"

DECLARE_MULTICAST_DELEGATE_FourParams(FOnTakeDamageSignature,float /*Damage*/,AActor* /*Instigator*/,bool /*bCritical*/,FGameplayTag /*DamageType*/);

UINTERFACE(MinimalAPI)
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

class LOLDEMO_API ICombatInterface
{
	GENERATED_BODY()

public:
	UFUNCTION( BlueprintImplementableEvent , BlueprintCallable)
	void UpdateFacingTarget(const FVector& TargetLocation);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	int32 GetCharacterLevel();
};

// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "GetCursorTarget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCursorTargetSignature , const FGameplayAbilityTargetDataHandle&, DataHandle);

UCLASS()
class LOLDEMO_API UGetCursorTarget : public UAbilityTask
{
	GENERATED_BODY()
public:
	UFUNCTION( BlueprintCallable , Category = "AbilityTask" , meta = (DisplayName = "GetCursorTarget" , 
		HidePin = "OwingAbility" , DefaultToSelf = "OwingAbility" , BlueprintInternalUseOnly = "true"))
	static UGetCursorTarget* CreateGetCursorTarget(UGameplayAbility* OwingAbility);
	
	UPROPERTY(BlueprintAssignable)
	FCursorTargetSignature Target;
	
private:
	virtual	void Activate() override;
	void SendMouseCursorData();
	void OnTargetDataReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActiveTag);
};

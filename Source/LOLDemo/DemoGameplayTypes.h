#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "DemoGameplayTypes.generated.h"

USTRUCT(BlueprintType)
struct FSpellCastRequest
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cast")
	FGameplayTag AbilityTag;

	// 注意：TWeakObjectPtr 不能暴露给蓝图
	UPROPERTY()
	TWeakObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cast")
	FVector TargetLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cast")
	bool bHasActorTarget = false;
};

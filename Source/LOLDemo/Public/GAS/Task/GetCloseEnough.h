// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "GetCloseEnough.generated.h"


class AAIController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGetCloseEnoughSignature, bool, bSuccess);

UCLASS()
class LOLDEMO_API UGetCloseEnough : public UAbilityTask
{
	GENERATED_BODY()
public:
	UGetCloseEnough();

	// 静态工厂函数，供 GA 中调用创建任务
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DisplayName = "GetCloseEnough", 
		HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static UGetCloseEnough* MoveToActor(
		UGameplayAbility* OwningAbility,
		AActor* TargetActor,
		float AcceptanceRadius = 200.f,
		bool bStopOnOverlap = true
	);

	// 移动完成（成功或失败）时广播
	UPROPERTY(BlueprintAssignable)
	FGetCloseEnoughSignature OnGetCloseEnoughDelegate;
	
	virtual void OnDestroy(bool bInOwnerFinished) override;
protected:
	virtual void Activate() override;
	
	
	// 移动完成回调，绑定到 AIController 的 OnMoveCompleted
	UFUNCTION()
	void OnMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result);

	UPROPERTY()
	TObjectPtr<AActor> TargetActor;

	float AcceptanceRadius;

	bool bStopOnOverlap;

	// 保存 AIController 引用，用于解绑和停止移动
	TWeakObjectPtr<AAIController> CachedAIController;

	bool bMoveCompleted;
};

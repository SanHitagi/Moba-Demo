// LOL Demo by lan 2026


#include "GAS/Task/GetCursorTarget.h"

#include "AbilitySystemComponent.h"
#include "LOLDemo/LOLDemo.h"

UGetCursorTarget* UGetCursorTarget::CreateGetCursorTarget(UGameplayAbility* OwingAbility)
{
	//创建AbilityTask实例
	UGetCursorTarget* MyObject = NewAbilityTask<UGetCursorTarget>(OwingAbility);
	return MyObject;
}

void UGetCursorTarget::Activate()
{
	//判断是否为本地客户端
	const bool bIsLocalControl = Ability->GetCurrentActorInfo()->IsLocallyControlled();
	if (bIsLocalControl)
	{
		//发送数据
		SendMouseCursorData();
	}
	else
	{
		const FGameplayAbilitySpecHandle SpecHandle = GetAbilitySpecHandle();
		const FPredictionKey Key = GetActivationPredictionKey();
		AbilitySystemComponent.Get()->AbilityTargetDataSetDelegate(SpecHandle,
			GetActivationPredictionKey()).AddUObject(this, &UGetCursorTarget::OnTargetDataReplicatedCallback);
		const bool bCalledDelegate = AbilitySystemComponent.Get()->CallReplicatedTargetDataDelegatesIfSet(SpecHandle,Key);
		if (!bCalledDelegate) SetWaitingOnRemotePlayerData();
	}
}

void UGetCursorTarget::SendMouseCursorData()
{
	//开启一个预测作用域（Prediction Window）
	FScopedPredictionWindow ScopedPrediction(AbilitySystemComponent.Get());
	//在客户端进行鼠标射线检测
	FHitResult Result;
	Ability->GetCurrentActorInfo()->PlayerController.Get()->GetHitResultUnderCursor(ECollisionChannel::ECC_GameTraceChannel2, false , Result);
	//把命中结果包装成 GAS 的 TargetData 格式
	FGameplayAbilityTargetDataHandle DataHandle;
	FGameplayAbilityTargetData_SingleTargetHit* Data = new FGameplayAbilityTargetData_SingleTargetHit();
	Data->HitResult = Result;
	DataHandle.Add(Data);
	//通过 Server RPC 把 TargetData 发送到服务器。
	AbilitySystemComponent->ServerSetReplicatedTargetData(GetAbilitySpecHandle(), 
		GetActivationPredictionKey(), DataHandle, FGameplayTag(), 
		AbilitySystemComponent->ScopedPredictionKey);
	//判断当前 Task 是否还应该广播
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		//在客户端本地广播 Target 委托，让技能立即拿到命中结果，不需要等服务器返回
		Target.Broadcast(DataHandle);
	}
}

void UGetCursorTarget::OnTargetDataReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActiveTag)
{
	AbilitySystemComponent->ConsumeClientReplicatedTargetData(GetAbilitySpecHandle() , GetActivationPredictionKey());
	//判断当前 Task 是否还应该广播
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		//在客户端本地广播 Target 委托，让技能立即拿到命中结果，不需要等服务器返回
		Target.Broadcast(DataHandle);
	}
}

// LOL Demo by lan 2026


#include "GAS/Task/GetCloseEnough.h"

#include "AbilitySystemComponent.h"
#include "GameFramework/Pawn.h"

UGetCloseEnough::UGetCloseEnough()
{
    bMoveCompleted = false;
}

UGetCloseEnough* UGetCloseEnough::MoveToActor(
    UGameplayAbility* OwningAbility,
    AActor* InTargetActor,
    float InAcceptanceRadius,
    bool bInStopOnOverlap)
{
    UGetCloseEnough* MyTask = NewAbilityTask<UGetCloseEnough>(OwningAbility);
    MyTask->TargetActor = InTargetActor;
    MyTask->AcceptanceRadius = InAcceptanceRadius;
    MyTask->bStopOnOverlap = bInStopOnOverlap;
    return MyTask;
}

void UGetCloseEnough::Activate()
{
    Super::Activate();

    // 1. 获取 Pawn 和 AIController
    APawn* AvatarPawn = Cast<APawn>(GetAvatarActor());
    if (!AvatarPawn)
    {
        OnGetCloseEnoughDelegate.Broadcast(false);
        EndTask();
        return;
    }

    AAIController* AIController = Cast<AAIController>(AvatarPawn->GetController());
    if (!AIController)
    {
        // 如果角色不是由 AIController 控制，任务无法执行导航移动
        OnGetCloseEnoughDelegate.Broadcast(false);
        EndTask();
        return;
    }

    CachedAIController = AIController;

    // 2. 绑定移动完成回调
    AIController->ReceiveMoveCompleted.AddDynamic(this, &UGetCloseEnough::OnMoveCompleted);

    // 3. 发起移动请求
    // AcceptanceRadius 就是“目标的一定范围”，Pawn 进入这个半径内就会停止
    // bStopOnOverlap = true 时，实际的停止距离会再加上 Pawn 的胶囊体半径
    EPathFollowingRequestResult::Type MoveResult = AIController->MoveToActor(
        TargetActor,
        AcceptanceRadius,
        bStopOnOverlap,
        true,  // bUsePathfinding
        true,  // bCanStrafe
        nullptr, // FilterClass
        true   // bAllowPartialPath
    );

    // 如果移动请求立即失败，直接结束任务
    if (MoveResult == EPathFollowingRequestResult::Failed)
    {
        OnGetCloseEnoughDelegate.Broadcast(false);
        EndTask();
    }
}

void UGetCloseEnough::OnMoveCompleted(FAIRequestID RequestID, const EPathFollowingResult::Type Result)
{
    if (bMoveCompleted) return;
    bMoveCompleted = true;

    // 判断移动是否成功（结果码为 Success 或部分成功）
    bool bSuccess = Result != EPathFollowingRequestResult::Failed;
    OnGetCloseEnoughDelegate.Broadcast(bSuccess);
    EndTask();
}

void UGetCloseEnough::OnDestroy(bool bInOwnerFinished)
{
    // 任务结束时解绑回调，避免悬空引用
    if (CachedAIController.IsValid())
    {
        CachedAIController->ReceiveMoveCompleted.RemoveDynamic(this, &UGetCloseEnough::OnMoveCompleted);
    }

    Super::OnDestroy(bInOwnerFinished);
}
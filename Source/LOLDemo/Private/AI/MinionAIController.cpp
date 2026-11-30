// LOL Demo by lan 2026


#include "AI/MinionAIController.h"

#include "EngineUtils.h"
#include "Character/MinionBase.h"
#include "GAS/DemoAbilitySystemComponent.h"
#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"

AMinionAIController::AMinionAIController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMinionAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	TargetSearchTimer -= DeltaSeconds;
	if (TargetSearchTimer <= 0.f)
	{
		UpdateTarget();
		TargetSearchTimer = 0.3f;
	}
	
	UpdateMovement(DeltaSeconds);
}

void AMinionAIController::UpdateTarget()
{
	APawn* MyPawn = GetPawn();
	if (!MyPawn) return;

	// 现有目标还有效就继续追
	if (CurrentTarget.IsValid() && !Cast<ACharacterBase>(CurrentTarget.Get())->IsDead()
		&& (CurrentTarget->GetActorLocation() - MyPawn->GetActorLocation()).Length() < MaxChaseDistance)
	{
		return;
	}

	CurrentTarget = nullptr;

	// 搜索最近的敌对单位
	float BestDist = MaxChaseDistance;
	AActor* Best = nullptr;

	for (TActorIterator<ACharacterBase> It(GetWorld()); It; ++It)
	{
		ACharacterBase* Other = *It;
		if (!IsValid(Other) || Other == Cast<ACharacterBase>(MyPawn) || Other->IsDead()) continue;

		// 阵营判断
		if (FGenericTeamId::GetAttitude(MyPawn, Other) != ETeamAttitude::Hostile) continue;

		const float Dis = FVector::Dist2D(MyPawn->GetActorLocation(), Other->GetActorLocation());

		if (Dis < BestDist)
		{
			BestDist = Dis;
			Best = Other;
		}
	}

	CurrentTarget = Best;
}

void AMinionAIController::UpdateMovement(float DeltaSeconds)
{
	APawn* MyPawn = GetPawn();
	if (!MyPawn) return;
	
	const float AttackRange = Cast<UDemoAttributeSet>(Cast<AMinionBase>(MyPawn)->GetAttributeSet())->GetAttackRange();
	
	if (CurrentTarget.IsValid() && !Cast<ACharacterBase>(CurrentTarget.Get())->IsDead())
	{
		const float Dist = FVector::Dist2D(MyPawn->GetActorLocation(), CurrentTarget->GetActorLocation());
		

		if (Dist > AttackRange)
		{
			RepathTimer -= DeltaSeconds;
			if (RepathTimer <= 0.f)
			{
				MoveToActor(CurrentTarget.Get(), AttackRange * AcceptRadiusPercent);
				RepathTimer = RepathInterval;
			}
		}
		else
		{
			StopMovement();
			TryAttack();
		}
		return;
	}

	if (AMinionBase* Minion = Cast<AMinionBase>(MyPawn))
	{
		if (Minion->HasLaneDestination())
		{
			const float DistToLaneEnd = FVector::Dist2D(MyPawn->GetActorLocation(), Minion->GetLaneDestination());
			
			if (DistToLaneEnd < AttackRange)
			{
				StopMovement();
				return;
			}

			RepathTimer -= DeltaSeconds;
			if (RepathTimer <= 0.f)
			{
				MoveToLocation(Minion->GetLaneDestination());
				RepathTimer = RepathInterval;
			}
		}
	}
}

void AMinionAIController::TryAttack() const
{
	AMinionBase* MyCharacter = Cast<AMinionBase>(GetPawn());
	if (!MyCharacter || !CurrentTarget.IsValid()) return;
	
	MyCharacter->SetAttackTarget(CurrentTarget.Get());
	if (UDemoAbilitySystemComponent* ASC = Cast<UDemoAbilitySystemComponent>(MyCharacter->GetAbilitySystemComponent()))
	{
		ASC->TryActivateAbilityByTag(FDemoGameplayTags::Get().Ability_Minion_BasicAttack);
	}
}

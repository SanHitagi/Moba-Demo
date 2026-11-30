// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MinionAIController.generated.h"

UCLASS()
class LOLDEMO_API AMinionAIController : public AAIController
{
	GENERATED_BODY()
public:
	AMinionAIController();

	virtual void Tick(float DeltaSeconds) override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "AI Controller | Enemy Info")
	float RepathInterval = 0.5f;

	TWeakObjectPtr<AActor> CurrentTarget;
	float RepathTimer = 0.f;
	float TargetSearchTimer = 0.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "AI Controller | Enemy Info")
	float AcceptRadiusPercent = 0.5f;
	
	UPROPERTY(EditDefaultsOnly, Category = "AI Controller | Enemy Info")
	float MaxChaseDistance = 1500.f;

	void UpdateTarget();
	void UpdateMovement(float DeltaSeconds);
	void TryAttack() const;
};

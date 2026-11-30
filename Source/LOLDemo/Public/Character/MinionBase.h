// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"
#include "MinionBase.generated.h"

struct FOnAttributeChangeData;

UCLASS()
class LOLDEMO_API AMinionBase : public ACharacterBase
{
	GENERATED_BODY()
	
public:
	AMinionBase();
	virtual void BeginPlay() override;
	//Combat Interface
	virtual int32 GetCharacterLevel_Implementation() override;
	
	virtual void Die() override;
	
	void SetLaneDestination(const FVector& InDestination);
	bool HasLaneDestination() const { return bHasLaneDestination; }
	FVector GetLaneDestination() const { return LaneDestination; }

	
protected:
	virtual void InitializeAbilityActorInfo() override;
	
	void OnMoveSpeedChanged(const FOnAttributeChangeData& Data);
	void OnHealthChanged(const FOnAttributeChangeData& Data);
	void RefreshHealthBar();
	
	UPROPERTY(BlueprintReadOnly, Category = "MinionInfo")
	int32 Level = 1;
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "MinionInfo")
	int32 Reward = 0;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "MinionInfo")
	float LifeSpanTime = 3.f;
	
	UPROPERTY()
	FVector LaneDestination = FVector::ZeroVector;

	UPROPERTY()
	bool bHasLaneDestination = false;
};

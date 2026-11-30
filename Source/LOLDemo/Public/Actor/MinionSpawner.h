// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MinionSpawner.generated.h"

class ACharacterBase;

UCLASS()
class LOLDEMO_API AMinionSpawner : public AActor
{
	GENERATED_BODY()
	
public:
	AMinionSpawner();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Minion Spawner")
	TArray<TSubclassOf<ACharacterBase>> MinionClasses;

	UPROPERTY(EditAnywhere, Category = "Minion Spawner")
	float SpawnInterval = 1.f;
	
	UPROPERTY(EditAnywhere, Category = "Spawn")
	float BatchInterval = 30.f;
	
	UPROPERTY(EditInstanceOnly, Category = "Spawn")
	TObjectPtr<AMinionSpawner> EnemySpawner;

	
	FTimerHandle SpawnTimer;
	
	int32 SpawnIndex;

	void SpawnMinion();

};

// LOL Demo by lan 2026


#include "Actor/MinionSpawner.h"

#include "Character/CharacterBase.h"
#include "Character/MinionBase.h"

AMinionSpawner::AMinionSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AMinionSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority() || MinionClasses.Num() == 0) return;   // ★ 只在服务器刷
	
	SpawnIndex = 0;
	SpawnMinion();
}

void AMinionSpawner::SpawnMinion()
{
	if (!HasAuthority() || MinionClasses.Num() == 0) return;
	
	if (TSubclassOf<ACharacterBase> ClassToSpawn = MinionClasses[SpawnIndex])
	{
		FVector SpawnLoc = GetActorLocation();

		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AMinionBase* Spawned = GetWorld()->SpawnActor<AMinionBase>(ClassToSpawn, SpawnLoc, GetActorRotation(), Params);
		
		if (Spawned && EnemySpawner)
		{
			Spawned->SetLaneDestination(EnemySpawner->GetActorLocation());
		}
	}
	
	++SpawnIndex;

	float NextInterval;

	if (SpawnIndex >= MinionClasses.Num())
	{
		// 一轮生成完 → 等批次间隔，索引归零
		SpawnIndex = 0;
		NextInterval = BatchInterval;
	}
	else
	{
		// 数组内 → 等逐个间隔
		NextInterval = SpawnInterval;
	}
	
	GetWorldTimerManager().SetTimer(SpawnTimer,this,&AMinionSpawner::SpawnMinion,NextInterval,false);          
}
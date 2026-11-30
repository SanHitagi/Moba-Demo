// LOL Demo by lan 2026


#include "Game/DemoAssetManager.h"

#include "AbilitySystemGlobals.h"
#include "GAS/DemoGameplayTags.h"

UDemoAssetManager& UDemoAssetManager::Get()
{
	check(GEngine)
	UDemoAssetManager* AssetManager = Cast<UDemoAssetManager>(GEngine->AssetManager);
	return *AssetManager;
}

void UDemoAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();
	
	FDemoGameplayTags::InitializeNativeGameplayTags();
	//GAS全局数据初始化
	UAbilitySystemGlobals::Get().InitGlobalData();
}

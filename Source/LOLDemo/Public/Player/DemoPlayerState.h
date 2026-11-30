// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "DemoPlayerState.generated.h"

struct FDemoItemData;
class UItemDataBase;
class UAttributeSet;
class UAbilitySystemComponent;

DECLARE_MULTICAST_DELEGATE_OneParam(FStateChangedSignature, int32);
DECLARE_MULTICAST_DELEGATE(FItemChangedSignature);

UCLASS()
class LOLDEMO_API ADemoPlayerState : public APlayerState,  public IAbilitySystemInterface
{
	GENERATED_BODY()
public:
	//Function
	ADemoPlayerState();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() { return AttributeSet; };
	
	//Custom
	int32 GetPlayerLevel() const;
	UFUNCTION(BlueprintPure)
	int32 GetGold() const;
	void AddGold(int32 Num);
	TArray<FName> GetOwnedItems() const;
	TObjectPtr<UItemDataBase> GetItemCatalog() const;
	int32 GetMaxItemNum() const { return MaxItemNum; };
	
	/** 购买并装备（服务器调用） */
	UFUNCTION(BlueprintCallable, Category = "Player State | Item")
	bool AddItem(FName ItemId);
    
	UFUNCTION(BlueprintCallable, Category = "Player State | Item")
	bool RemoveItem(FName ItemId);
	
	
	//Delegate
	FStateChangedSignature LevelChangedDelegate;
	FStateChangedSignature XPChangedDelegate;
	FStateChangedSignature SpellPointChangedDelegate;
	FStateChangedSignature GoldChangedDelegate;
	FItemChangedSignature OwnedItemsChangedDelegate;
	
protected:
	//Pointers
	//Pointers_Components
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_OwnedItems, Category = "Player State | Item")
	TArray<FName> OwnedItems;

	UPROPERTY(EditDefaultsOnly, Category = "Player State | Item")
	TObjectPtr<UItemDataBase> ItemCatalog;   // ← 装备目录
	
	UFUNCTION(BlueprintPure, Category = "Player State | Item")
	int32 GetSellPrice(FName ItemId);
	
	UFUNCTION(BlueprintPure, Category = "Player State | Item")
	bool CanAfford(FName ItemId) const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Player State | Item")
	float SellRefundRatio = 0.5f;
	
	void RefreshItemEffects();
	
	//PlayerInfo
	UPROPERTY(VisibleAnywhere , ReplicatedUsing = OnRep_Level)
	int32 Level = 1;
	UPROPERTY(VisibleAnywhere , ReplicatedUsing = OnRep_XP)
	int32 XP = 0;
	UPROPERTY(VisibleAnywhere , ReplicatedUsing = OnRep_SpellPoint)
	int32 SpellPoint = 1;
	UPROPERTY(EditDefaultsOnly , ReplicatedUsing = OnRep_Gold)
	int32 Gold = 500;
	UPROPERTY(EditDefaultsOnly)
	int32 MaxItemNum = 6;
	
	//Rep Function
	UFUNCTION()
	void OnRep_Level(int32 PreviousLeve);
	UFUNCTION()
	void OnRep_XP(int32 PreviousXP);
	UFUNCTION()
	void OnRep_SpellPoint(int32 PreviousSpellPoint);
	UFUNCTION()
	void OnRep_Gold(int32 PreviousGold);
	UFUNCTION()
	void OnRep_OwnedItems();
};

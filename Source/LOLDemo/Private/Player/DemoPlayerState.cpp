// LOL Demo by lan 2026


#include "Player/DemoPlayerState.h"

#include "AbilitySystemComponent.h"
#include "GAS/DemoAbilitySystemComponent.h"
#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"
#include "Item/ItemDataBase.h"
#include "Net/UnrealNetwork.h"

ADemoPlayerState::ADemoPlayerState()
{
	NetUpdateFrequency = 100.f;
	
	AbilitySystemComponent = CreateDefaultSubobject<UDemoAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	
	AttributeSet = CreateDefaultSubobject<UDemoAttributeSet>("AttributeSet");
}

UAbilitySystemComponent* ADemoPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

int32 ADemoPlayerState::GetPlayerLevel() const
{
	return Level;
}

int32 ADemoPlayerState::GetGold() const
{
	return Gold;
}

void ADemoPlayerState::AddGold(int32 Num)
{
	if (!HasAuthority()) return;
	Gold += Num;
	OnRep_Gold(Gold);
}

TArray<FName> ADemoPlayerState::GetOwnedItems() const
{
	return OwnedItems;
}

TObjectPtr<UItemDataBase> ADemoPlayerState::GetItemCatalog() const
{
	return ItemCatalog;
}

void ADemoPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ADemoPlayerState, Level);
	DOREPLIFETIME(ADemoPlayerState, XP);
	DOREPLIFETIME(ADemoPlayerState, SpellPoint);
	DOREPLIFETIME(ADemoPlayerState, Gold);
}

bool ADemoPlayerState::AddItem(FName ItemId)
{
	if (!HasAuthority() || !ItemCatalog) return false;
	
	if (OwnedItems.Num() >= MaxItemNum)
	{
		return false;
	}

	const FDemoItemData* Item = ItemCatalog->FindItem(ItemId);
	if (!Item) return false;
	if (Gold < Item->Price) return false;

	Gold -= Item->Price;
	OwnedItems.Add(ItemId);
	RefreshItemEffects();

	OnRep_Gold(Gold);
	OnRep_OwnedItems();
	return true;
}

bool ADemoPlayerState::RemoveItem(FName ItemId)
{
	if (!HasAuthority() || !ItemCatalog) return false;

	const int32 Index = OwnedItems.IndexOfByKey(ItemId);
	if (Index == INDEX_NONE) return false;

	if (const FDemoItemData* Item = ItemCatalog->FindItem(ItemId))
	{
		Gold += FMath::FloorToInt(Item->Price * SellRefundRatio);
	}

	OwnedItems.RemoveAt(Index);
	RefreshItemEffects();
	OnRep_Gold(Gold);
	OnRep_OwnedItems();
	return true;
}

int32 ADemoPlayerState::GetSellPrice(FName ItemId)
{
	return FMath::FloorToInt(ItemCatalog->FindItem(ItemId)->Price * SellRefundRatio);
}

bool ADemoPlayerState::CanAfford(FName ItemId) const
{
	return ItemCatalog->FindItem(ItemId) && Gold >= ItemCatalog->FindItem(ItemId)->Price;
}

void ADemoPlayerState::RefreshItemEffects()
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || !ItemCatalog) return;
	
	UDemoAttributeSet* MyAS = Cast<UDemoAttributeSet>(AttributeSet);
	if (!MyAS) return;
	
	const float HealthBefore    = MyAS->GetHealth();
	const float MaxHealthBefore = MyAS->GetMaxHealth();

	MyAS->bSuppressHealthSync = true;
	
	// ① 清空
	FGameplayTagContainer ItemTag;
	ItemTag.AddTag(FDemoGameplayTags::Get().Effect_Buff_Item);
	ASC->RemoveActiveEffectsWithGrantedTags(ItemTag);

	// ② 按 ID 重新应用
	for (const FName& ItemId : OwnedItems)
	{
		const FDemoItemData* Item = ItemCatalog->FindItem(ItemId);
		if (!Item) continue;

		for (const TSubclassOf<UGameplayEffect>& EffectClass : Item->StatEffects)
		{
			if (!EffectClass) continue;

			FGameplayEffectContextHandle Ctx = ASC->MakeEffectContext();
			Ctx.AddSourceObject(this);

			const FGameplayEffectSpecHandle Spec =
				ASC->MakeOutgoingSpec(EffectClass, 1.f, Ctx);

			if (Spec.IsValid())
			{
				ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
			}
		}
	}
	
	MyAS->bSuppressHealthSync = false;

	// ⑤ ★ 显式计算最终 Health
	const float MaxHealthDelta = MyAS->GetMaxHealth() - MaxHealthBefore;

	const float NewHealth = FMath::Clamp(HealthBefore + MaxHealthDelta,0.f, MyAS->GetMaxHealth());

	MyAS->SetHealth(NewHealth);
}

void ADemoPlayerState::OnRep_Level(int32 PreviousLeve)
{
	LevelChangedDelegate.Broadcast(PreviousLeve);
}

void ADemoPlayerState::OnRep_XP(int32 PreviousXP)
{
	XPChangedDelegate.Broadcast(PreviousXP);
}

void ADemoPlayerState::OnRep_SpellPoint(int32 PreviousSpellPoint)
{
	SpellPointChangedDelegate.Broadcast(PreviousSpellPoint);
}

void ADemoPlayerState::OnRep_Gold(int32 PreviousGold)
{
	GoldChangedDelegate.Broadcast(PreviousGold);
	OwnedItemsChangedDelegate.Broadcast();
}

void ADemoPlayerState::OnRep_OwnedItems()
{
	OwnedItemsChangedDelegate.Broadcast();
}

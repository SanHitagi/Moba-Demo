// LOL Demo by lan 2026


#include "GAS/DemoAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Character/CharacterBase.h"
#include "Character/PlayerBase.h"
#include "GAS/DemoGameplayTags.h"
#include "Net/UnrealNetwork.h"

UDemoAttributeSet::UDemoAttributeSet()
{
	
}

void UDemoAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	// UE 网络属性复制（Replicated Property）的注册
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, Health, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, MaxHealth, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, PhysicalPower, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, MagicPower, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, PhysicalResistance, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, MagicResistance, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, MoveSpeed, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, AttackSpeed, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, AttackRange, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, DamageReduction, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, HealthRegen, COND_None , REPNOTIFY_Always);
	
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, Mana, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, MaxMana, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, CooldownReduction, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, CriticalChance, COND_None , REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDemoAttributeSet, CriticalMultiplier, COND_None , REPNOTIFY_Always);

}

void UDemoAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	//在属性值变化前，对属性值进行范围限制 Clamp
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
}

void UDemoAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);
	
	if (bSuppressHealthSync) return;
	
	const float Delta = NewValue - OldValue;
	if (Attribute == GetMaxHealthAttribute())
	{
		SetHealth(GetHealth() + Delta);
	}
	if (Attribute == GetMaxManaAttribute())
	{
		SetMana(GetMana() + Delta);
	}
}

void UDemoAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data); 
	
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		// ★ 广播要在 Clamp 之前，拿到原始伤害
		const float Delta = Data.EvaluatedData.Magnitude;    // 负数是扣血
		if (Data.EvaluatedData.Magnitude < 0.f)
		{
			FGameplayTagContainer AssetTags;
			Data.EffectSpec.GetAllAssetTags(AssetTags);
			FDemoGameplayTags Tags = FDemoGameplayTags::Get();
			FGameplayTag DamageType = Tags.Damage_Type_Physical;
			const bool bCritical = AssetTags.HasTag(FDemoGameplayTags::Get().Data_CriticalMultiplier);
			
			if      (AssetTags.HasTag(Tags.Damage_Type_True))  DamageType = Tags.Damage_Type_True;
			else if (AssetTags.HasTag(Tags.Damage_Type_Magical)) DamageType = Tags.Damage_Type_Magical;
			else                                               DamageType = Tags.Damage_Type_Physical;
			
			OnDamageDelegate.Broadcast(FMath::Abs(Delta), bCritical, Data.Target.GetAvatarActor(), Data.EffectSpec.GetContext().GetEffectCauser(), DamageType);
			
			if (UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent())
			{
				if (APlayerBase* MyPlayer = Cast<APlayerBase>(ASC->GetAvatarActor()))
				{
					MyPlayer->ApplyCombatTimerEffect();
				}
			}
		}
		
		SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));
		
		if (bAttributesInitialized && !bSuppressHealthSync)
		{
			if (GetHealth() <= 0.f)
			{
				if (UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent())
				{
					if (!ASC->HasMatchingGameplayTag(FDemoGameplayTags::Get().State_Dead))
					{
						if (ACharacterBase* Char = Cast<ACharacterBase>(ASC->GetAvatarActor()))
						{
							Cast<ACharacterBase>(Data.EffectSpec.GetContext().GetEffectCauser())->SetAttackTarget(nullptr);
							Char->SetDead(true);          // 服务器标记 + 广播复制
						}
						ASC->AddLooseGameplayTag(FDemoGameplayTags::Get().State_Dead);
					}
				}
			}
		}
	}
}

TArray<FGameplayAttribute> UDemoAttributeSet::GetAllAttributes()
{
	TArray<FGameplayAttribute> Result;

    for (TFieldIterator<FStructProperty> It(StaticClass()); It; ++It)
    {
        FStructProperty* Prop = *It;

        if (Prop->Struct == FGameplayAttributeData::StaticStruct())
        {
            Result.Add(FGameplayAttribute(Prop));
        }
    }

    // 按名字排序，显示顺序稳定
    Result.Sort([](const FGameplayAttribute& A, const FGameplayAttribute& B)
    {
        return A.GetName() < B.GetName();
    });

    return Result;
}

void UDemoAttributeSet::OnRep_Health(const FGameplayAttributeData& PreviousHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, Health, PreviousHealth);
}

void UDemoAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& PreviousMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, MaxHealth, PreviousMaxHealth);
}

void UDemoAttributeSet::OnRep_Mana(const FGameplayAttributeData& PreviousMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, Mana, PreviousMana);
}

void UDemoAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& PreviousMaxMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, MaxMana, PreviousMaxMana);
}

void UDemoAttributeSet::OnRep_PhysicalPower(const FGameplayAttributeData& PreviousPhysicalPower) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, PhysicalPower, PreviousPhysicalPower);
}

void UDemoAttributeSet::OnRep_MagicPower(const FGameplayAttributeData& PreviousMagicPower) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, MagicPower, PreviousMagicPower);
}

void UDemoAttributeSet::OnRep_PhysicalResistance(const FGameplayAttributeData& PreviousPhysicalResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, PhysicalResistance, PreviousPhysicalResistance);
}

void UDemoAttributeSet::OnRep_MagicResistance(const FGameplayAttributeData& PreviousMagicResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, MagicResistance, PreviousMagicResistance);
}

void UDemoAttributeSet::OnRep_MoveSpeed(const FGameplayAttributeData& PreviousMoveSpeed) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, MoveSpeed, PreviousMoveSpeed);
}

void UDemoAttributeSet::OnRep_AttackSpeed(const FGameplayAttributeData& PreviousAttackSpeed) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, AttackSpeed, PreviousAttackSpeed);
}

void UDemoAttributeSet::OnRep_AttackRange(const FGameplayAttributeData& PreviousAttackRange) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, AttackRange, PreviousAttackRange);
}

void UDemoAttributeSet::OnRep_DamageReduction(const FGameplayAttributeData& PreviousDamageReduction) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, DamageReduction, PreviousDamageReduction);
 }

void UDemoAttributeSet::OnRep_HealthRegen(const FGameplayAttributeData& PreviousHealthRegen) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, HealthRegen, PreviousHealthRegen);
}

void UDemoAttributeSet::OnRep_CooldownReduction(const FGameplayAttributeData& PreviousCooldownReduction) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, CooldownReduction, PreviousCooldownReduction);
}

void UDemoAttributeSet::OnRep_CriticalChance(const FGameplayAttributeData& PreviousCriticalChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, CriticalChance, PreviousCriticalChance);
}

void UDemoAttributeSet::OnRep_CriticalMultiplier(const FGameplayAttributeData& PreviousCriticalMultiplier) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDemoAttributeSet, CriticalMultiplier, PreviousCriticalMultiplier);
}

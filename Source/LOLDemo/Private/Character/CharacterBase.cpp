// LOL Demo by lan 2026

#include "Character/CharacterBase.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/DemoAbilitySystemComponent.h"
#include "GAS/DemoGameplayTags.h"
#include "Net/UnrealNetwork.h"
#include "Player/DemoPlayerController.h"
#include "UI/FloatingTextWidgetComponent.h"

ACharacterBase::ACharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
}

bool ACharacterBase::IsDead() const
{
	return bDead;
}

void ACharacterBase::SetDead(bool InDead)
{
	bDead = InDead;
}

UAnimMontage* ACharacterBase::GetBasicAttackMontage()
{
	return BasicAttackMontage;
}

void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ACharacterBase, AttackTarget);
	DOREPLIFETIME(ACharacterBase, bDead);
}

FGenericTeamId ACharacterBase::GetGenericTeamId() const
{
	return TeamID;
}

void ACharacterBase::SetGenericTeamId(FGenericTeamId GenericTeamId)
{
	TeamID = GenericTeamId;
}

void ACharacterBase::OnDeadTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0) Die();
}

void ACharacterBase::Die()
{
	bDead = true;
	SetActorEnableCollision(false);
	GetCharacterMovement()->DisableMovement();
	GetCharacterMovement()->StopMovementImmediately();
	if (DeathMontage) PlayAnimMontage(DeathMontage);
}

void ACharacterBase::SetAttackTarget(AActor* Target)
{
	if (Target) AttackTarget = Target;
}

AActor* ACharacterBase::GetAttackTarget()
{
	return AttackTarget;
}

UAbilitySystemComponent* ACharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ACharacterBase::ShowDamageNumber(float Damage, bool bCritical, FGameplayTag DamageType)
{
	if (!FloatingTextWidgetClass) return;
    
	// 在目标头顶生成一个 WidgetComponent
	UFloatingTextWidgetComponent* Comp = NewObject<UFloatingTextWidgetComponent>(this, FloatingTextWidgetClass);
	Comp->RegisterComponent();
	Comp->SetWidgetSpace(EWidgetSpace::Screen);   // ★ 固定屏幕大小
	Comp->SetFloatingDamageText(Damage, bCritical, DamageType);
	Comp->SetWorldLocation(GetActorLocation() + FloatingTextOffset);
	Comp->InitWidget();
}

void ACharacterBase::OnTakenDamage(float Damage, bool bCritical, AActor* Taker,  AActor* Attacker, FGameplayTag DamageType)
{
	if (!HasAuthority()) return;
	
	if (IsValid(Attacker))
	{
		LastInstigator = Attacker;
	}

	// ① 攻击者是玩家 → 通知他（数字显示在被击者身上）
	if (APawn* AttackerPawn = Cast<APawn>(Attacker))
	{
		if (ADemoPlayerController* AttackerPC = Cast<ADemoPlayerController>(AttackerPawn->GetController()))
		{
			AttackerPC->ClientShowDamageNumber(Damage, Taker, bCritical, DamageType);
		}
	}

	// ② 被击者是玩家 → 也通知他（数字同样显示在他自己身上）
	if (ADemoPlayerController* VictimPC = Cast<ADemoPlayerController>(GetController()))
	{
		VictimPC->ClientShowDamageNumber(Damage, Taker, bCritical, DamageType);
	}
}

void ACharacterBase::InitializeAbilityActorInfo()
{
	// null
}

void ACharacterBase::AddBasicAbility() const
{
	if (!HasAuthority()) return;
	
	if (UDemoAbilitySystemComponent* ASC = Cast<UDemoAbilitySystemComponent>(AbilitySystemComponent))
	{
		ASC->AddAbilityToCharacter(StartupAbilities);
	}
}

void ACharacterBase::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || !EffectClass) return;

	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	Context.AddSourceObject(this);

	const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(EffectClass, Level, Context);
	if (!Spec.IsValid()) return;

	ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
}

void ACharacterBase::OnRep_Dead()
{
	if (bDead) Die();
}

void ACharacterBase::InitializeCommonAttributes()
{
	// ── 1. 权限检查：只在服务器执行 ──
	if (!HasAuthority()) return;
	// ── 2. 获取 ASC ──
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return;

	// ── 3. 读取当前角色的数值 ──
	if (!CommonAttributeTable || AttributeRowName.IsNone()) return;
	static const FString ContextString(TEXT("CommonAttributeData"));
	const FCommonAttributeData* Stats = CommonAttributeTable->FindRow<FCommonAttributeData>(AttributeRowName, ContextString);
	if (!Stats) return;
	
	// ── 4. 构造 GE Spec ──
	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(DefaultCommonAttributeClass, 1.f, Context);
	if (!SpecHandle.IsValid()) return;

	// ── 5. 通过 SetByCaller 注入数值 ──
	const FDemoGameplayTags DemoGameplayTags = FDemoGameplayTags::Get();
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_Health, Stats->Health);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_MaxHealth, Stats->MaxHealth);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_PhysicalPower, Stats->PhysicalPower);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_MagicPower, Stats->MagicPower);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_PhysicalResistance, Stats->PhysicalResistance);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_MagicResistance, Stats->MagicResistance);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_MoveSpeed, Stats->MoveSpeed);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_AttackSpeed, Stats->AttackSpeed);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_AttackRange, Stats->AttackRange);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_DamageReduction, Stats->DamageReduction);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Common_HealthRegen, Stats->HealthRegen);

	// ── 6. 应用到自身 ──
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	
	if (HealthRegenEffectClass)
	{
		ApplyEffectToSelf(HealthRegenEffectClass, 1.f);
	}
}

void ACharacterBase::HighlightActor_Implementation()
{
	GetMesh()->SetRenderCustomDepth(true);
}

void ACharacterBase::UnHighlightActor_Implementation()
{
	GetMesh()->SetRenderCustomDepth(false);
}


// LOL Demo by lan 2026


#include "Character/PlayerBase.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GAS/DemoAbilitySystemComponent.h"
#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"
#include "Player/DemoPlayerController.h"
#include "Player/DemoPlayerState.h"


APlayerBase::APlayerBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetRootComponent());
	
	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);

	// 切断旋转继承
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritYaw = false;
	SpringArm->bInheritRoll = false;
	SpringArm->bUsePawnControlRotation = false;
	Camera->bUsePawnControlRotation = false;

	// 设置固定的视角参数
	SpringArm->SetRelativeRotation(FRotator(-45.0f, 0.0f, 0.0f)); // 向下俯视约45度
	SpringArm->TargetArmLength = 1000.0f; // 调整臂长
}

void APlayerBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (!bHasMoveDestination) return;

	const FVector Current = GetActorLocation();

	if (FVector::Dist2D(Current, MoveDestination) < 50.f)
	{
		bHasMoveDestination = false;
		return;
	}

	const FVector Dir = (MoveDestination - Current).GetSafeNormal2D();
	AddMovementInput(Dir, 1.f);
}

void APlayerBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	//服务端初始化
	InitializeAbilityActorInfo();
	//赋予初始属性和能力
	AddBasicAbility();
}

void APlayerBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	//客服端初始化
	InitializeAbilityActorInfo();
}

void APlayerBase::Die()
{
	Super::Die();
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->CancelAbilities();     // 取消所有正在进行的技能
	}
	// 通知 PC 开始倒计时
	if (ADemoPlayerController* PC = Cast<ADemoPlayerController>(GetController()))
	{
		PC->StartRespawnTimer();
	}
}

void APlayerBase::Revive()
{
	bDead = false;
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return;

	// ① 移除死亡 Tag（必须先做，否则 GA 仍被挡）
	ASC->RemoveLooseGameplayTag(FDemoGameplayTags::Get().State_Dead);

	// ② 恢复血量
	if (UDemoAttributeSet* MyAS = Cast<UDemoAttributeSet>(AttributeSet))
	{
		MyAS->SetHealth(MyAS->GetMaxHealth());
	}

	// ③ 恢复移动与碰撞
	SetActorEnableCollision(true);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	// ④ 传送回出生点
	SetActorLocationAndRotation(SpawnLocation, SpawnRotation);
}

bool APlayerBase::IsGASReady() const
{
	return GetAbilitySystemComponent() != nullptr;
}

float APlayerBase::GetAttackRange()
{
	if (const UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		const float Num = ASC->GetNumericAttribute(UDemoAttributeSet::GetAttackRangeAttribute());
		return Num;
	}
	return 100.f;
}

void APlayerBase::SetMoveDestination(const FVector& InDestination)
{
	MoveDestination = InDestination;
	bHasMoveDestination = true;
}

int32 APlayerBase::GetCharacterLevel_Implementation()
{
	return GetPlayerState<ADemoPlayerState>()->GetPlayerLevel();
}

void APlayerBase::BeginPlay()
{
	Super::BeginPlay();
	SpawnLocation = GetActorLocation();
	SpawnRotation = GetActorRotation();
}

void APlayerBase::InitializeAbilityActorInfo()
{
	//初始化GAS
	if (ADemoPlayerState* AuraPlayerState = GetPlayerState<ADemoPlayerState>())
	{
		//初始化 ASC 的 ActorInfo，逻辑上ASC属于PlayerState，实际上作用于Player的Character
		AuraPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(AuraPlayerState,this);
		Cast<UDemoAbilitySystemComponent>(AuraPlayerState->GetAbilitySystemComponent())->SetAbilityActorInfo();
		//获取ASC和Attribute
		AbilitySystemComponent = AuraPlayerState->GetAbilitySystemComponent();
		AttributeSet = AuraPlayerState->GetAttributeSet();
		//OnASCRegisteredDelegate.Broadcast(AbilitySystemComponent);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			UDemoAttributeSet::GetMoveSpeedAttribute()).AddUObject(this, &APlayerBase::OnMoveSpeedChange);
		GetCharacterMovement()->MaxWalkSpeed = AbilitySystemComponent->GetNumericAttribute(UDemoAttributeSet::GetMoveSpeedAttribute());
	}
	
	//初始化属性
	InitializeCommonAttributes();
	
	if (ADemoPlayerController* MyPC = Cast<ADemoPlayerController>(GetController()))
	{
		MyPC->InitPlayerHUD(AbilitySystemComponent);
	}
	
	if (UDemoAttributeSet* MyAS = Cast<UDemoAttributeSet>(AttributeSet))
	{
		MyAS->bAttributesInitialized = true;
		MyAS->OnDamageDelegate.AddUObject(this, &ACharacterBase::OnTakenDamage);
	}
	
	if (OnAbilitySystemReady.IsBound())
	{
		OnAbilitySystemReady.Broadcast(AbilitySystemComponent);
	}
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->RegisterGameplayTagEvent(FDemoGameplayTags::Get().State_Dead, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ACharacterBase::OnDeadTagChanged);
		
		ASC->GetGameplayAttributeValueChangeDelegate(UDemoAttributeSet::GetHealthAttribute()).AddUObject(this, &APlayerBase::OnHealthChanged);
		
		if (ASC->HasMatchingGameplayTag(FDemoGameplayTags::Get().State_Dead))
		{
			OnDeadTagChanged(FDemoGameplayTags::Get().State_Dead, 1);
		}
	}
	
	// ★ 英雄专属被动
	for (const TSubclassOf<UGameplayEffect>& EffectClass : PassiveEffects)
	{
		ApplyEffectToSelf(EffectClass, 1.f);
	}
}

void APlayerBase::InitializeCommonAttributes()
{
	Super::InitializeCommonAttributes();
	//ApplyEffectToSelf(DefaultPlayerAttributes , 1.f);
}

void APlayerBase::InitializePlayerAttributes()
{
	// ── 1. 权限检查：只在服务器执行 ──
	if (!HasAuthority()) return;
	// ── 2. 获取 ASC ──
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return;

	// ── 3. 读取当前角色的数值 ──
	if (!PlayerAttributeTable || AttributeRowName.IsNone()) return;
	static const FString ContextString(TEXT("PlayerAttributeData"));
	const FPlayerAttributeData* Stats = PlayerAttributeTable->FindRow<FPlayerAttributeData>(AttributeRowName, ContextString);
	if (!Stats) return;
	
	// ── 4. 构造 GE Spec ──
	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(DefaultPlayerAttributeClass, 1.f, Context);
	if (!SpecHandle.IsValid()) return;

	// ── 5. 通过 SetByCaller 注入数值 ──
	const FDemoGameplayTags DemoGameplayTags = FDemoGameplayTags::Get();
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Player_Mana, Stats->Mana);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Player_MaxMana, Stats->MaxMana);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Player_CooldownReduction, Stats->CooldownReduction);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Player_CriticalChance, Stats->CriticalChance);
	SpecHandle.Data->SetSetByCallerMagnitude(DemoGameplayTags.Attribute_Player_CriticalMultiplier, Stats->CriticalMultiplier);

	// ── 6. 应用到自身 ──
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void APlayerBase::OnMoveSpeedChange(const FOnAttributeChangeData& Data)
{
	GetCharacterMovement()->MaxWalkSpeed = Data.NewValue;
}

void APlayerBase::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	//
}

void APlayerBase::ApplyCombatTimerEffect()
{
	if (CombatTimerEffectClass)
	{
		ApplyEffectToSelf(CombatTimerEffectClass, 1.f);
	}
}

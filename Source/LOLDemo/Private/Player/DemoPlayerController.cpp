// LOL Demo by lan 2026


#include "Player/DemoPlayerController.h"

#include "AbilitySystemComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Character/CharacterBase.h"
#include "Character/PlayerBase.h"
#include "GAS/DemoAbilitySystemComponent.h"
#include "GAS/DemoGameplayTags.h"
#include "GAS/Ability/DemoGameplayAbility.h"
#include "Player/DemoEnhancedInputComponent.h"
#include "Player/DemoPlayerState.h"
#include "UI/PlayerHUDWidget.h"

ADemoPlayerController::ADemoPlayerController()
{
	
}

void ADemoPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	CursorTrace();
	UpdatePendingCast(); 
}

void ADemoPlayerController::CursorTrace()
{
	GetHitResultUnderCursor(ECollisionChannel::ECC_GameTraceChannel2,false,CursorHit);
	if (!CursorHit.bBlockingHit) return;
	
	LastActor = ThisActor;
	if (IsValid(CursorHit.GetActor()) && CursorHit.GetActor()->Implements<UHighlightInterface>())
	{
		ThisActor = CursorHit.GetActor();
	}
	else
	{
		ThisActor = nullptr;
	}
	
	//根据前对象和现对象的空值情况进行分类讨论
	if (LastActor != ThisActor)
	{
		UnHighLightActor(LastActor);
		HighLightActor(ThisActor);
	}

}

void ADemoPlayerController::DebugAddItem(FName ItemId)
{
	if (!IsLocalController()) return;
	ServerPurchaseItem(ItemId);
}

void ADemoPlayerController::DebugRemoveItem(FName ItemId)
{
	if (!IsLocalController()) return;
	ServerSellItem(ItemId);
}

void ADemoPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	//设置增强输入
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(InputContext , 0);
	}
	
	//设置鼠标显示
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	
	//配置输入模式
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void ADemoPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	//使用自建的增强输入系统，绑定按键操作
	UDemoEnhancedInputComponent* DemoInputComponent = CastChecked<UDemoEnhancedInputComponent>(InputComponent);
	DemoInputComponent->BindAction(MoveAction , ETriggerEvent::Started , this, &ADemoPlayerController::OnMoveAction);
	DemoInputComponent->BindAbilityAction(InputConfig , this , &ThisClass::AbilityInputTagPressed ,
						&ThisClass::AbilityInputTagReleased , &ThisClass::AbilityInputTagHeld);
}

void ADemoPlayerController::OnMoveAction(const FInputActionValue& Value)
{
	// 从鼠标光标位置发射射线，检测可见性通道
	if (GetHitResultUnderCursor(ECC_Visibility, false, CursorHit))
	{
		CancelBasicAttack();
		// HitResult.Location 就是点击到的世界坐标
		MoveToLocation(CursorHit.Location);
	}
}

void ADemoPlayerController::UpdatePendingCast()
{
	if (PendingCastTarget.Get() && !IsValid(PendingCastTarget.Get()))
	{
		PendingCastTarget = nullptr;
	}

	if (!PendingCastTarget.IsValid()) return;

	AActor* Target = PendingCastTarget.Get();
	ACharacterBase* TargetChar = Cast<ACharacterBase>(Target);
	APlayerBase* MyChar = Cast<APlayerBase>(GetPawn());

	if (!MyChar || !TargetChar || TargetChar->IsDead())
	{
		ClearPendingCast();
		return;
	}

	const float Dist = FVector::Dist2D(MyChar->GetActorLocation(), Target->GetActorLocation());

	// ★ 统一用属性攻击距离（0.95 留点余量，避免边界抖动）
	const float Range = MyChar->GetAttackRange() * 0.95f;

	// ── 不在范围 → 走过去 ──
	if (Dist > Range)
	{
		if (FVector::Dist2D(LastIssuedDestination, Target->GetActorLocation()) > 100.f)
		{
			MoveToLocation(Target->GetActorLocation());
			LastIssuedDestination = Target->GetActorLocation();
		}
		return;
	}

	// ── 到位 → 攻击 ──
	StopMoving();

	MyChar->SetAttackTarget(Target);
	if (!HasAuthority()) ServerSetAttackTarget(Target);

	if (UDemoAbilitySystemComponent* ASC = GetASC())
	{
		ASC->TryActivateAbilityByInputTag(FDemoGameplayTags::Get().Input_Attack,EAbilityCastType::Targeted);
	}
}

void ADemoPlayerController::StopMoving()
{
	if (APawn* MyPawn = GetPawn())
	{
		MoveToLocation(MyPawn->GetActorLocation());   // 目的地设成自己 = 立即到达停止
	}
}

void ADemoPlayerController::ClearPendingCast()
{
	PendingCastTarget = nullptr;
	LastIssuedDestination = FVector::ZeroVector;

	if (APlayerBase* MyChar = Cast<APlayerBase>(GetPawn()))
	{
		MyChar->SetAttackTarget(nullptr);
		if (!HasAuthority()) ServerSetAttackTarget(nullptr);
	}
}

float ADemoPlayerController::GetCastRangeFromInput(FGameplayTag InputTag)
{
	// 普攻：走属性（会被装备改）
	if (InputTag.MatchesTagExact(FDemoGameplayTags::Get().Input_Attack))
	{
		if (APlayerBase* MyChar = Cast<APlayerBase>(GetPawn())) return MyChar->GetAttackRange();
	}

	// 技能：从 GA 的 CDO 读 CastRange
	if (UDemoAbilitySystemComponent* ASC = GetASC())
	{
		for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
		{
			if (!Spec.Ability || !Spec.DynamicAbilityTags.HasTagExact(InputTag)) continue;

			const UDemoGameplayAbility* GA = Cast<UDemoGameplayAbility>(Spec.Ability);
			
			if (GA && GA->GetCastType() == EAbilityCastType::Targeted) return GA->GetCastRange();
		}
	}
	return 200.f;
}

void ADemoPlayerController::CancelBasicAttack()
{
	// ★ 先取消正在进行的普攻
	if (UDemoAbilitySystemComponent* ASC = GetASC())
	{
		FGameplayTagContainer CancelTags;
		CancelTags.AddTag(FDemoGameplayTags::Get().Ability_Common_BasicAttack);
		ASC->CancelAbilities(&CancelTags);
		ClearPendingCast();
	}
}

void ADemoPlayerController::ServerSetAttackTarget_Implementation(AActor* NewTarget)
{
	if (ACharacterBase* Char = Cast<ACharacterBase>(GetPawn()))
	{
		Char->SetAttackTarget(NewTarget);
	}
}

void ADemoPlayerController::MoveToLocation(const FVector& Location)
{
	if (APlayerBase* MyChar = Cast<APlayerBase>(GetPawn()))
	{
		// 对玩家控制的 Pawn 同样有效，它会使用导航系统寻路e
		//UAIBlueprintHelperLibrary::SimpleMoveToLocation(MyPawn->GetController(), Location);
		//UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ClickNiagaraSystem, Location);
		MyChar->SetMoveDestination(Location);
	}
}

void ADemoPlayerController::InitPlayerHUD(UAbilitySystemComponent* ASC)
{
	if (PlayerHUD || !PlayerHUDClass || !ASC) return;    // ★ 只创建一次
	if (!IsLocalController()) return;                    // 服务器不建

	PlayerHUD = CreateWidget<UPlayerHUDWidget>(this, PlayerHUDClass);
	if (!PlayerHUD) return;

	PlayerHUD->SetAbilitySystemComponent(ASC);
	PlayerHUD->AddToViewport();
}

void ADemoPlayerController::StartRespawnTimer()
{
	ClearPendingCast();
	GetWorldTimerManager().SetTimer(RespawnTimer, this, &ADemoPlayerController::OnRespawnTimerEnd, RespawnTime,false);
}

void ADemoPlayerController::ServerPurchaseItem_Implementation(FName ItemId)
{
	if (ADemoPlayerState* MyPS = GetPlayerState<ADemoPlayerState>())
	{
		MyPS->AddItem(ItemId);
	}
}

void ADemoPlayerController::ServerSellItem_Implementation(FName ItemId)
{
	if (ADemoPlayerState* MyPS = GetPlayerState<ADemoPlayerState>())
	{
		MyPS->RemoveItem(ItemId);
	}
}

void ADemoPlayerController::ClientShowDamageNumber_Implementation(float Damage, AActor* Victim, bool bCritical, FGameplayTag DamageType)
{
	if (!IsValid(Victim)) return;

	if (ACharacterBase* VictimChar = Cast<ACharacterBase>(Victim))
	{
		// 客户端自己判断是不是"我承受的"
		VictimChar->ShowDamageNumber(Damage, bCritical, DamageType);
	}
}

void ADemoPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
}

void ADemoPlayerController::HighLightActor(AActor* Actor)
{
	if (IsValid(Actor) && Actor->Implements<UHighlightInterface>())
	{
		IHighlightInterface::Execute_HighlightActor(Actor);
	}
}

void ADemoPlayerController::UnHighLightActor(AActor* Actor)
{
	if (IsValid(Actor) && Actor->Implements<UHighlightInterface>())
	{
		IHighlightInterface::Execute_UnHighlightActor(Actor);
	}
}

UDemoAbilitySystemComponent* ADemoPlayerController::GetASC()
{
	if (AbilitySystemComponent == nullptr)
	{
		AbilitySystemComponent = Cast<UDemoAbilitySystemComponent>(
			UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	}
	return AbilitySystemComponent;
}

void ADemoPlayerController::AbilityInputTagPressed(FGameplayTag InputTag)
{
	UDemoAbilitySystemComponent* ASC = GetASC();
	if (!ASC) return;

	const FDemoGameplayTags DemoTags = FDemoGameplayTags::Get();
	
	if (InputTag.MatchesTagExact(DemoTags.Input_Attack))
	{
		AActor* CursorActor = CursorHit.GetActor();
		ACharacterBase* CursorChar = Cast<ACharacterBase>(CursorActor);

		if (IsEnemy(CursorActor) && CursorChar && !CursorChar->IsDead())
		{
			// ★ 换了目标 → 取消当前攻击（避免旧攻击的后摇还在播，人已经在走）
			if (PendingCastTarget.Get() != CursorActor)
			{
				CancelBasicAttack();
			}
			PendingCastTarget = CursorActor;
		}
		else
		{
			// ★ 点地面 → 取消攻击（这就是"后摇打断"）
			CancelBasicAttack();
			PendingCastTarget = nullptr;
			MoveToLocation(CursorHit.Location);
		}
		return;
	}
	
	ASC->TryActivateAbilityByInputTag(InputTag, EAbilityCastType::Instant);
}

void ADemoPlayerController::AbilityInputTagReleased(FGameplayTag InputTag)
{
	//if (GetASC() && GetASC()->HasMatchingGameplayTag(FDemoGameplayTags::Get().Player_Block_InputReleased)) return;
	
	if (InputTag == FDemoGameplayTags::Get().Input_Attack) return;
	
	if (GetASC()) GetASC()->AbilityInputTagReleased(InputTag);
}

void ADemoPlayerController::AbilityInputTagHeld(FGameplayTag InputTag)
{
	UDemoAbilitySystemComponent* ASC = GetASC();
	if (!ASC) return;

	// Targeted 类技能必须走位，不走 Held
	if (ASC->HasAbilityWithCastType(InputTag, EAbilityCastType::Targeted)) return;

	// 左键走 PendingCast
	if (InputTag.MatchesTagExact(FDemoGameplayTags::Get().Input_Attack)) return;

	ASC->AbilityInputTagHeld(InputTag);
}

bool ADemoPlayerController::IsEnemy(AActor* Actor)
{
	return IsValid(Actor) && Actor->Implements<UCombatInterface>() && FGenericTeamId::GetAttitude(GetPawn(), Actor) != ETeamAttitude::Friendly;
}

void ADemoPlayerController::OnRespawnTimerEnd()
{
	if (APlayerBase* MyChar = Cast<APlayerBase>(GetPawn()))
	{
		MyChar->Revive();
	}
}

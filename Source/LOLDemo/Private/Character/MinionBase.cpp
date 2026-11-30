// LOL Demo by lan 2026


#include "Character/MinionBase.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/DemoAbilitySystemComponent.h"
#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"
#include "Player/DemoPlayerState.h"
#include "UI/DemoUserWidget.h"
#include "UI/HealthBarWidget.h"

AMinionBase::AMinionBase()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel1, ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);
	
	AbilitySystemComponent = CreateDefaultSubobject<UDemoAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	AttributeSet = CreateDefaultSubobject<UDemoAttributeSet>("AttributeSet"); 
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;
	
	HealthBar = CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBar->SetupAttachment(GetRootComponent());
	HealthBar->SetWidgetSpace(EWidgetSpace::Screen);
}

int32 AMinionBase::GetCharacterLevel_Implementation()
{
	return Level;
}

void AMinionBase::Die()
{
	Super::Die();
	// ② 隐藏血条
	if (HealthBar) { HealthBar->SetVisibility(false); }
	if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
	
	if (HasAuthority())
	{
		if (AActor* Killer = LastInstigator.Get())
		{
			if (ADemoPlayerState* KillerPS = Cast<ADemoPlayerState>(Cast<APawn>(Killer)->GetPlayerState()))
			{
				KillerPS->AddGold(Reward);
			}
		}
	}
	
	SetLifeSpan(LifeSpanTime);
}

void AMinionBase::SetLaneDestination(const FVector& InDestination)
{
	LaneDestination = InDestination;
	bHasLaneDestination = true;
}

void AMinionBase::BeginPlay()
{
	Super::BeginPlay();
	InitializeAbilityActorInfo();
	
	if (UDemoAbilitySystemComponent* ASC = Cast<UDemoAbilitySystemComponent>(AbilitySystemComponent))
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UDemoAttributeSet::GetMoveSpeedAttribute())
			.AddUObject(this, &AMinionBase::OnMoveSpeedChanged);
		
		ASC->GetGameplayAttributeValueChangeDelegate(UDemoAttributeSet::GetHealthAttribute())
			.AddUObject(this, &AMinionBase::OnHealthChanged);

		ASC->GetGameplayAttributeValueChangeDelegate(UDemoAttributeSet::GetMaxHealthAttribute())
			.AddUObject(this, &AMinionBase::OnHealthChanged);
		
		if (HasAuthority())
		{
			for (const TSubclassOf<UGameplayAbility>& Ability : StartupAbilities)
			{
				FGameplayAbilitySpec Spec = FGameplayAbilitySpec(Ability, 1);
				ASC->GiveAbility(Spec);
			}
		}
	}
	
	RefreshHealthBar();
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->RegisterGameplayTagEvent(FDemoGameplayTags::Get().State_Dead, EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &ACharacterBase::OnDeadTagChanged);
		
		if (ASC->HasMatchingGameplayTag(FDemoGameplayTags::Get().State_Dead))
		{
			OnDeadTagChanged(FDemoGameplayTags::Get().State_Dead, 1);
		}
	}
	
	//绑定Health和MaxHealth的回调
	if (const UDemoAttributeSet* Attribute = Cast<UDemoAttributeSet>(AttributeSet))
	{
		GetCharacterMovement()->MaxWalkSpeed = Attribute->GetMoveSpeed();
	}

}

void AMinionBase::InitializeAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this,this);
	Cast<UDemoAbilitySystemComponent>(AbilitySystemComponent)->SetAbilityActorInfo();
	if (HasAuthority())
	{
		InitializeCommonAttributes();
	}
	if (UDemoAttributeSet* MyAS = Cast<UDemoAttributeSet>(AttributeSet))
	{
		MyAS->bAttributesInitialized = true;
		MyAS->OnDamageDelegate.AddUObject(this, &ACharacterBase::OnTakenDamage);
	}
}

void AMinionBase::OnMoveSpeedChanged(const FOnAttributeChangeData& Data)
{
	GetCharacterMovement()->MaxWalkSpeed = Data.NewValue;
}

void AMinionBase::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	RefreshHealthBar();
}

void AMinionBase::RefreshHealthBar()
{
	if (!HealthBar) return;

	UHealthBarWidget* Widget = Cast<UHealthBarWidget>(HealthBar->GetUserWidgetObject());
	if (!Widget) return;

	const UDemoAttributeSet* AS = Cast<UDemoAttributeSet>(AttributeSet);
	if (!AS) return;

	Widget->UpdateHealthBar(AS->GetHealth(), AS->GetMaxHealth());
}

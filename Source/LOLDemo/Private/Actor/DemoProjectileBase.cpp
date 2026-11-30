// LOL Demo by lan 2026

#include "Actor/DemoProjectileBase.h"

#include "AbilitySystemComponent.h"
#include "GenericTeamAgentInterface.h"
#include "Character/CharacterBase.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"

ADemoProjectileBase::ADemoProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// ── 碰撞体 ──
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	CollisionComp->InitSphereRadius(15.f);
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionComp->SetCollisionObjectType(ECollisionChannel::ECC_GameTraceChannel1);
	CollisionComp->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &ADemoProjectileBase::OnBeginOverlap);
	RootComponent = CollisionComp;

	// ── 网格（用一个球体占位）──
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// ── 移动 ──
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->InitialSpeed = 2000.f;
	ProjectileMovement->MaxSpeed = 2000.f;
	ProjectileMovement->ProjectileGravityScale = 0.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bIsHomingProjectile = false;

	// ── 网络 ──
	bReplicates = true;
	AActor::SetReplicateMovement(true);

}

void ADemoProjectileBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (ProjectileMovement->bIsHomingProjectile)
	{
		if (Cast<ACharacterBase>(ProjectileParams.HomingTarget)->IsDead() || !IsValid(ProjectileParams.HomingTarget))
		{
			Destroy();      // 目标没了，攻击作废
		}
	}
}

void ADemoProjectileBase::InitProjectile(const FProjectileParams& InParams)
{
	ProjectileParams = InParams;

	if (!ProjectileMovement) return;

	if (ProjectileParams.HomingTarget && ProjectileParams.HomingTarget->GetRootComponent())
	{
		CurrentTarget = ProjectileParams.HomingTarget;
		ProjectileMovement->bIsHomingProjectile = true;
		ProjectileMovement->HomingTargetComponent = ProjectileParams.HomingTarget->GetRootComponent();
		ProjectileMovement->HomingAccelerationMagnitude = 8000.f;
	}
	else
	{
		ProjectileMovement->bIsHomingProjectile = false;
	}
}

void ADemoProjectileBase::BeginPlay()
{
	Super::BeginPlay();
}

void ADemoProjectileBase::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority()) return;
	if (!IsValid(OtherActor) || OtherActor == this) return;
	if (OtherActor == ProjectileParams.Instigator) return;
	
	if (ProjectileParams.HomingTarget)
	{
		if (OtherActor != ProjectileParams.HomingTarget) return;     // 穿过：不伤害、不销毁

		// 命中目标
		ApplyDamageToTarget(OtherActor);
		Destroy();
		return;
	}
	
	if (ProjectileParams.Instigator)
	{
		if (FGenericTeamId::GetAttitude(ProjectileParams.Instigator, OtherActor) != ETeamAttitude::Hostile)
		{
			return;
		}
	}

	if (HitActors.Contains(OtherActor)) return;
	HitActors.Add(OtherActor);

	ApplyDamageToTarget(OtherActor);

	if (!ProjectileParams.bPiercing)
	{
		Destroy();
	}
}

void ADemoProjectileBase::ApplyDamageToTarget(AActor* Target)
{
	if (!Target || !ProjectileParams.DamageEffectClass) return;

	UAbilitySystemComponent* SourceAsc = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(ProjectileParams.Instigator);
	UAbilitySystemComponent* TargetAsc = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);

	if (!SourceAsc || !TargetAsc) return;

	// 建立带 Instigator 的 Context
	FGameplayEffectContextHandle Context = SourceAsc->MakeEffectContext();
	Context.AddSourceObject(ProjectileParams.Instigator);
	Context.AddInstigator(ProjectileParams.Instigator, ProjectileParams.Instigator);

	FGameplayEffectSpecHandle Spec =SourceAsc->MakeOutgoingSpec(ProjectileParams.DamageEffectClass, 1.f, Context);
	if (!Spec.IsValid()) return;

	const FDemoGameplayTags& DemoTags = FDemoGameplayTags::Get();
	
	if (HasAuthority())
	{
		const float CritChance = SourceAsc->GetNumericAttribute(UDemoAttributeSet::GetCriticalChanceAttribute());
		const float Multiplier = SourceAsc->GetNumericAttribute(UDemoAttributeSet::GetCriticalMultiplierAttribute());
		CriticalMultiplier = FMath::RandRange(1,100) < CritChance ? Multiplier : 1.f;
		if (CriticalMultiplier > 1.f) Spec.Data->AddDynamicAssetTag(FDemoGameplayTags::Get().Data_CriticalMultiplier);
	}

	Spec.Data->SetSetByCallerMagnitude(DemoTags.Data_BaseDamage,    ProjectileParams.BaseDamage);
	Spec.Data->SetSetByCallerMagnitude(DemoTags.Data_PhysicalScaling,     ProjectileParams.ADScaling);
	Spec.Data->SetSetByCallerMagnitude(DemoTags.Data_MagicalScaling,     ProjectileParams.APScaling);
	Spec.Data->SetSetByCallerMagnitude(DemoTags.Data_CriticalMultiplier, CriticalMultiplier);
	Spec.Data->AddDynamicAssetTag(ProjectileParams.DamageType);

	SourceAsc->ApplyGameplayEffectSpecToTarget(*Spec.Data, TargetAsc);
}


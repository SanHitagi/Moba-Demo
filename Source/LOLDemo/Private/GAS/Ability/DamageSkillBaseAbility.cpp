// LOL Demo by lan 2026


#include "GAS/Ability/DamageSkillBaseAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Actor/DemoProjectileBase.h"
#include "Character/CharacterBase.h"
#include "Engine/OverlapResult.h"
#include "Game/ProjectileTypes.h"
#include "GAS/DemoAttributeSet.h"
#include "GAS/DemoGameplayTags.h"

void UDamageSkillBaseAbility::GetAttackTarget()
{
	 if (AActor* Target = Cast<ACharacterBase>(GetAvatarActorFromActorInfo())->GetAttackTarget())
	 {
	 	TargetActor = Target;
	 }
}

void UDamageSkillBaseAbility::ApplyDamageToActor(AActor* Target)
{
	if (IsRadius && Target)
	{
		TargetActor = Target;
	}
	else
	{
		GetAttackTarget();
		if (!CheckAttackTargetValid() || !DamageEffectClass) return;
	}

	UAbilitySystemComponent* SourceAsc = GetAbilitySystemComponentFromActorInfo();
	UAbilitySystemComponent* TargetAsc = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (!SourceAsc || !TargetAsc) return;

	FGameplayEffectContextHandle Context = SourceAsc->MakeEffectContext();
	Context.AddSourceObject(this);      // ← 让 ExecCalc 能间接拿到 GA

	FGameplayEffectSpecHandle Spec = SourceAsc->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), Context);
	if (!Spec.IsValid()) return;
	
	if (GetActorInfo().IsNetAuthority())
	{
		const float CritChance = SourceAsc->GetNumericAttribute(UDemoAttributeSet::GetCriticalChanceAttribute());
		const float Multiplier = SourceAsc->GetNumericAttribute(UDemoAttributeSet::GetCriticalMultiplierAttribute());
		CriticalMultiplier = FMath::RandRange(1,100) < CritChance ? Multiplier : 1.f;
		if (CriticalMultiplier > 1.f) Spec.Data->AddDynamicAssetTag(FDemoGameplayTags::Get().Data_CriticalMultiplier);
	}

	const FDemoGameplayTags& Tags = FDemoGameplayTags::Get();
	Spec.Data->SetSetByCallerMagnitude(Tags.Data_BaseDamage, BaseDamage);
	Spec.Data->SetSetByCallerMagnitude(Tags.Data_PhysicalScaling, PhysicalScaling);
	Spec.Data->SetSetByCallerMagnitude(Tags.Data_MagicalScaling, MagicalScaling);
	Spec.Data->SetSetByCallerMagnitude(Tags.Data_CriticalMultiplier, CriticalMultiplier);
	Spec.Data->AddDynamicAssetTag(DamageType);

	SourceAsc->ApplyGameplayEffectSpecToTarget(*Spec.Data, TargetAsc);
}

bool UDamageSkillBaseAbility::CheckAttackTargetValid()
{
	GetAttackTarget();
	if (!TargetActor || !Cast<ACharacterBase>(TargetActor)) return false;
	if (ACharacterBase* Target = Cast<ACharacterBase>(TargetActor))
	{
		if (Target->IsDead()) return false;
	}
	return true;
}

ADemoProjectileBase* UDamageSkillBaseAbility::SpawnProjectile()
{
    if (!GetActorInfo().IsNetAuthority() || !ProjectileClass) return nullptr;

    AActor* Avatar = GetAvatarActorFromActorInfo();
    if (!Avatar) return nullptr;
	
    FVector SpawnLocation = Avatar->GetActorLocation();

	SpawnLocation += Avatar->GetActorForwardVector() * 50.f + FVector(0.f, 0.f, 60.f);
	
    if (ACharacterBase* Char = Cast<ACharacterBase>(Avatar))
    {
        if (USkeletalMeshComponent* MeshComp = Char->GetMesh())
        {
            if (MeshComp->DoesSocketExist(ProjectileSocketName))
            {
                SpawnLocation = MeshComp->GetSocketLocation(ProjectileSocketName);
            }
        }
    }
	
	

    FRotator SpawnRotation = Avatar->GetActorRotation();

    if (bProjectileHoming && CheckAttackTargetValid())
    {
        const FVector AimPoint = TargetActor->GetActorLocation() + FVector(0.f, 0.f, TargetActor->GetSimpleCollisionHalfHeight());
        SpawnRotation = (AimPoint - SpawnLocation).Rotation();
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = Avatar;
    SpawnParams.Instigator = Cast<APawn>(Avatar);
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    ADemoProjectileBase* Projectile = GetWorld()->SpawnActor<ADemoProjectileBase>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);

    if (!Projectile) return nullptr;

    FProjectileParams Params;

    Params.BaseDamage        = BaseDamage;
    Params.ADScaling         = PhysicalScaling;
    Params.APScaling         = MagicalScaling;
    Params.Instigator        = Avatar;
    Params.DamageEffectClass = DamageEffectClass;

    // 伤害类型：没配默认物理
    Params.DamageType = DamageType.IsValid() ? DamageType : FDemoGameplayTags::Get().Damage_Type_Physical;

    // 指向性 vs 非指向性
    Params.HomingTarget = bProjectileHoming ? TargetActor : nullptr;

    Params.bPiercing = bProjectilePiercing;

    Projectile->InitProjectile(Params);

    return Projectile;
}

void UDamageSkillBaseAbility::GetEnemiesInRadius(const FVector RadiusOrigin, const float Radius, TArray<ACharacterBase*>& OutEnemies)
{
	OutEnemies.Reset();

	AActor* Avatar = GetAvatarActorFromActorInfo();
	if (!Avatar || Radius <= 0.f) return;

	TArray<FOverlapResult> Overlaps;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Avatar);

	GetWorld()->OverlapMultiByChannel(Overlaps, RadiusOrigin, FQuat::Identity, ECC_Pawn,
		FCollisionShape::MakeSphere(Radius), Params);

	for (const FOverlapResult& R : Overlaps)
	{
		ACharacterBase* Other = Cast<ACharacterBase>(R.GetActor());
		if (!IsValid(Other) || Other == Avatar || Other->IsDead()) continue;
		if (OutEnemies.Contains(Other)) continue;
		if (FGenericTeamId::GetAttitude(Avatar, Other) != ETeamAttitude::Hostile) continue;
		
		OutEnemies.Add(Other);
	}
}



void UDamageSkillBaseAbility::StartPeriodicPulse(const float InPeriodTime, const int32 InPeriodCount)
{
	if (InPeriodTime <= 0.f || InPeriodCount <= 0) return;
	
	StopTimer();
	
	// 记录次数（<= 0 走无限模式）
	PeriodCount = (InPeriodCount > 0) ? InPeriodCount : 0;

	// 立刻触发第一次
	HandlePeriod();

	// 如果只打一次就已经打完了，不用起 Timer
	if (InPeriodCount > 0 && PeriodCount == 0) return;

	GetWorld()->GetTimerManager().SetTimer(PeriodTimer,this,&UDamageSkillBaseAbility::HandlePeriod,InPeriodTime,true);
}

void UDamageSkillBaseAbility::HandlePeriod()
{
	InPeriod();
	// 无限模式：不需要计数
	if (PeriodCount <= 0) return;
	
	--PeriodCount;
	
	if (PeriodCount == 0) StopTimer();
}

void UDamageSkillBaseAbility::StopTimer()
{
	GetWorld()->GetTimerManager().ClearTimer(PeriodTimer);
	PeriodCount = 0;
}
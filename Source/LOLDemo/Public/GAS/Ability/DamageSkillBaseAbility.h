// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GAS/Ability/DemoGameplayAbility.h"
#include "DamageSkillBaseAbility.generated.h"

class ACharacterBase;
class ADemoProjectileBase;

UCLASS()
class LOLDEMO_API UDamageSkillBaseAbility : public UDemoGameplayAbility
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "DamageAbility")
	void GetAttackTarget();
	
	UFUNCTION(BlueprintCallable, Category = "DamageAbility")
	void ApplyDamageToActor(AActor* Target = nullptr);
	
	UFUNCTION(BlueprintCallable, Category = "DamageAbility")
	bool CheckAttackTargetValid();
	
	UFUNCTION(BlueprintCallable, Category = "DamageAbility")
	ADemoProjectileBase* SpawnProjectile();
	
	UFUNCTION(BlueprintCallable, Category = "DamageAbility")
	void GetEnemiesInRadius(FVector RadiusOrigin, float Radius, TArray<ACharacterBase*>& OutEnemies);
	void StopTimer();

	UFUNCTION(BlueprintCallable, Category = "DamageAbility")
	void StartPeriodicPulse(float InPeriodTime, int32 InPeriodCount);
	
	void HandlePeriod();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "DamageAbility")
	void InPeriod();
	
protected:
	//Montage
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Montage")
	UAnimMontage* AttackMontage;
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "DamageAbility | Montage")
	float DefaultPlayRate = 1.f;
	
	//Target Skill Info
	UPROPERTY(BlueprintReadOnly, Category = "DamageAbility | Skill Info")
	AActor* TargetActor;
	
	//Damage
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Damage")
	FGameplayTag DamageType;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Damage")
	float BaseDamage;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Damage")
	float PhysicalScaling;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Damage")
	float MagicalScaling;
	UPROPERTY(BlueprintReadOnly, Category = "DamageAbility | Damage")
	float CriticalMultiplier = 1.f;
	
	//Radial
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Radiul")
	bool IsRadius = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Radiul")
	float DamageInRadial = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Radiul")
	float DamageOutRadial = 0.f;
	
	//Projectile
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Projectile")
	TSubclassOf<ADemoProjectileBase> ProjectileClass;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Projectile")
	FName ProjectileSocketName = FName("range attack socket");
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Projectile")
	bool bProjectileHoming = true;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Projectile")
	bool bProjectilePiercing = false;
	
	//Period
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Radiul")
	float PeriodTime = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DamageAbility | Radiul")
	int32 PeriodCount = 0;
	FTimerHandle PeriodTimer;
};

// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Game/ProjectileTypes.h"
#include "DemoProjectileBase.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;

UCLASS()
class LOLDEMO_API ADemoProjectileBase : public AActor
{
	GENERATED_BODY()

public:
	ADemoProjectileBase();
	virtual void Tick(float DeltaSeconds) override;
	
	/** GA 调用：初始化参数（只在服务器有意义） */
	UFUNCTION(BlueprintCallable, Category = "Projectile")
	void InitProjectile(const FProjectileParams& InParams);
protected:
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	void ApplyDamageToTarget(AActor* Target);

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> CollisionComp;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComp;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<AActor> CurrentTarget;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	FProjectileParams ProjectileParams;

	UPROPERTY()
	TSet<TObjectPtr<AActor>> HitActors;
	
	UPROPERTY(BlueprintReadOnly, Category = "DamageAbility | Damage")
	float CriticalMultiplier = 1.f;
};

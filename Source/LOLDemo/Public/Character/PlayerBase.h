// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"
#include "PlayerBase.generated.h"

class UFloatingTextWidgetComponent;
struct FOnAttributeChangeData;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnAbilitySystemReady, UAbilitySystemComponent*);

USTRUCT(BlueprintType)
struct FPlayerAttributeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Mana = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxMana = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CooldownReduction = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CriticalChance = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CriticalMultiplier = 0.f;
};

UCLASS()
class LOLDEMO_API APlayerBase : public ACharacterBase
{
	GENERATED_BODY()
public:
	APlayerBase();
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void Die() override;
	void Revive();
	bool IsGASReady() const;
	UFUNCTION(BlueprintCallable)
	float GetAttackRange();
	void SetMoveDestination(const FVector& InDestination);
	TArray<TSubclassOf<UGameplayAbility>> GetSkillBarAbilities() const { return SkillBarAbilities; };
	
	//Combat Interface
	virtual int32 GetCharacterLevel_Implementation() override;
	
	FOnAbilitySystemReady OnAbilitySystemReady;
	
	void ApplyCombatTimerEffect();
	
protected:
	
	
	virtual void InitializeAbilityActorInfo() override;
	virtual void InitializeCommonAttributes() override;
	void InitializePlayerAttributes();
	
	//Attribute
	void OnMoveSpeedChange(const FOnAttributeChangeData& Data);
	void OnHealthChanged(const FOnAttributeChangeData& Data);
	
	//Move
	UPROPERTY()
	FVector MoveDestination = FVector::ZeroVector;
	bool bHasMoveDestination = false;
	
	
	//Component
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArm;
	
	//Attribute
	UPROPERTY(EditDefaultsOnly , BlueprintReadOnly , Category="Player Info | Attribute")
	TSubclassOf<UGameplayEffect> DefaultPlayerAttributeClass;
	UPROPERTY(EditDefaultsOnly, Category = "Player Info | Attribute")
	TObjectPtr<UDataTable> PlayerAttributeTable;
	
	
	//Revive
	UPROPERTY(EditDefaultsOnly , BlueprintReadOnly , Category="Player Info | Base Info")
	FVector SpawnLocation;
	UPROPERTY(EditDefaultsOnly , BlueprintReadOnly , Category="Player Info | Base Info")
	FRotator SpawnRotation;
	
	//Effect
	UPROPERTY(EditDefaultsOnly, Category = "Player Info | Gameplay Effect")
	TArray<TSubclassOf<UGameplayEffect>> PassiveEffects;
	UPROPERTY(EditDefaultsOnly, Category = "Player Info | Gameplay Effect")
	TSubclassOf<UGameplayEffect> CombatTimerEffectClass;
	
	
	//UI
	UPROPERTY(EditDefaultsOnly, Category="Character Info | UI")
	TArray<TSubclassOf<UGameplayAbility>> SkillBarAbilities;
};

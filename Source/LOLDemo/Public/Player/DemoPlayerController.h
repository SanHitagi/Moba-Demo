// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/PlayerController.h"
#include "DemoPlayerController.generated.h"

class UItemDataBase;
class UFloatingTextWidgetComponent;
class UPlayerHUDWidget;
class UPlayerHealthBarWidget;
class UDemoUserWidget;
class UAbilitySystemComponent;
class UInputConfig;
struct FGameplayTag;
class UDemoAbilitySystemComponent;
class UNiagaraSystem;
class UInputAction;
class UInputMappingContext;
class USplineComponent;
struct FInputActionValue;

UCLASS()
class LOLDEMO_API ADemoPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	ADemoPlayerController();
	virtual void Tick(float DeltaSeconds) override;
	void CursorTrace();
	UFUNCTION(BlueprintCallable)
	void MoveToLocation(const FVector& Location);
	
	void InitPlayerHUD(UAbilitySystemComponent* ASC);
	UFUNCTION(BlueprintPure)
	UPlayerHUDWidget* GetPlayerHUD() const {return PlayerHUD;};
	
	void StartRespawnTimer();
	
	UFUNCTION(Client, Unreliable)
	void ClientShowDamageNumber(float Damage, AActor* Victim, bool bCritical, FGameplayTag DamageType);
	UFUNCTION(Server, Reliable) 
	void ServerPurchaseItem(FName ItemId);
	UFUNCTION(Server, Reliable) 
	void ServerSellItem(FName ItemId);
	
	
	UFUNCTION(BlueprintCallable)
	void DebugAddItem(FName ItemId);
	UFUNCTION(BlueprintCallable)
	void DebugRemoveItem(FName ItemId);
	
protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	
	virtual void SetupInputComponent() override;
	void OnMoveAction(const FInputActionValue& Value);
	
	void UpdatePendingCast();
	void StopMoving();
	void ClearPendingCast();
	float GetCastRangeFromInput(FGameplayTag InputTag);
	void CancelBasicAttack();
	UFUNCTION(Server, Reliable)
	void ServerSetAttackTarget(AActor* NewTarget);

	static void HighLightActor(AActor* Actor);
	static void UnHighLightActor(AActor* Actor);
	
	UDemoAbilitySystemComponent* GetASC();
	
	UPROPERTY()
	TObjectPtr<UDemoAbilitySystemComponent> AbilitySystemComponent;
	
	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);
	void AbilityInputTagHeld(FGameplayTag InputTag);
	
	UPROPERTY(EditDefaultsOnly,Category="Input")
	TObjectPtr<UInputMappingContext> InputContext;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AttackAction;
	UPROPERTY(EditDefaultsOnly,Category="Input")
	TObjectPtr<UInputConfig> InputConfig;
	
	UPROPERTY(BlueprintReadOnly, Category = "Input")
	FVector CacheDestination;
	
	UPROPERTY()
	TObjectPtr<AActor> LastActor;
	UPROPERTY()
	TObjectPtr<AActor> ThisActor;
	
	bool IsEnemy(AActor* Actor);
	
	FHitResult CursorHit;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> ClickNiagaraSystem; 
	
	FGameplayTag PendingCastTag;
	TWeakObjectPtr<AActor> PendingCastTarget;
	FVector LastIssuedDestination = FVector::ZeroVector;
	
	//UI
	UPROPERTY(EditDefaultsOnly, Category = "Player Controller | UI")
	TSubclassOf<UPlayerHUDWidget> PlayerHUDClass;
	
	UPROPERTY()
	TObjectPtr<UPlayerHUDWidget> PlayerHUD;
	
	FTimerHandle RespawnTimer;
	UPROPERTY(EditDefaultsOnly)
	float RespawnTime;
	void OnRespawnTimerEnd();
    	
};

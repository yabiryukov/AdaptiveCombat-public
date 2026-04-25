#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "Animation/AnimationAsset.h"
#include "ACEnemyCharacter.generated.h"

class AACCharacter;

UCLASS()
class ADAPTIVECOMBAT_API AACEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AACEnemyCharacter();

protected:
	virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
    float MaxHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentHealth, Category = "Stats")
    float CurrentHealth;

    UFUNCTION()
    void OnRep_CurrentHealth();

    void HandleDeath();
    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float AttackDamage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float AttackRange;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float AttackCooldown;

    float LastAttackTime;

    void TryAttackPlayer();
    
    AACCharacter* FindClosestTarget() const;
    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    UAnimationAsset* WalkAnimation;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    UAnimationAsset* AttackAnimation;

    FTimerHandle AttackAnimationTimerHandle;

    void PlayWalkAnimation();

    UFUNCTION(NetMulticast, Reliable)
    void MulticastPlayAttackAnimation();
    
public:
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual float TakeDamage(
        float DamageAmount,
        struct FDamageEvent const& DamageEvent,
        class AController* EventInstigator,
        AActor* DamageCauser) override;
    
};

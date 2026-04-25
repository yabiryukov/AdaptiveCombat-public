#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"
#include "InputActionValue.h"
#include "Blueprint/UserWidget.h"
#include "NiagaraSystem.h"
#include "ACCharacter.generated.h"

UCLASS()
class ADAPTIVECOMBAT_API AACCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AACCharacter();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    
protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
    float MaxHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentHealth, Category = "Stats")
    float CurrentHealth;
    
    UFUNCTION()
    void OnRep_CurrentHealth();

    void HandleDeath();
    
    FTimerHandle RespawnTimerHandle;

    void RespawnCharacter();
    
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    class UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    class UInputAction* MoveAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    class UInputAction* LookAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    class UInputAction* JumpAction;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    class UInputAction* FireAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float FireDamage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float FireRange;

    void Fire();

    UFUNCTION(Server, Reliable)
    void ServerFire();
    
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> PlayerHUDClass;

    UPROPERTY()
    UUserWidget* PlayerHUD;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_IsDead, Category = "Stats")
    bool bIsDead;

    UFUNCTION()
    void OnRep_IsDead();

    void UpdateDeathState();
    
    UFUNCTION(NetMulticast, Unreliable)
    void MulticastShowTracer(const FVector& TraceStart, const FVector& TraceEnd);
    
    UPROPERTY(EditDefaultsOnly, Category = "VFX")
    UNiagaraSystem* BulletTracerEffect;
    
    void ShowTracer(const FVector& TraceStart, const FVector& TraceEnd);
    
    FVector GetTracerStartLocation() const;
    
public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintPure, Category = "Stats")
    float GetCurrentHealth() const;

    UFUNCTION(BlueprintPure, Category = "Stats")
    float GetMaxHealth() const;

    UFUNCTION(BlueprintPure, Category = "Stats")
    bool IsDead() const;
    
    virtual float TakeDamage(
        float DamageAmount,
        struct FDamageEvent const& DamageEvent,
        class AController* EventInstigator,
        AActor* DamageCauser) override;
};

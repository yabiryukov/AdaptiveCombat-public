#include "ACEnemyCharacter.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/DamageEvents.h"
#include "ACGameMode.h"
#include "ACCharacter.h"
#include "TimerManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ACEnemyAIController.h"

AACEnemyCharacter::AACEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

    bReplicates = true;
    
    AIControllerClass = AACEnemyAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    
    MaxHealth = 100.0f;
    CurrentHealth = MaxHealth;
    
    AttackDamage = 10.0f;
    AttackRange = 250.0f;
    AttackCooldown = 1.0f;
    LastAttackTime = -1000.0f;
}


void AACEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
    CurrentHealth = MaxHealth;

    PlayWalkAnimation();
}


void AACEnemyCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    TryAttackPlayer();
}


void AACEnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


void AACEnemyCharacter::OnRep_CurrentHealth()
{
    if (CurrentHealth <= 0.0f)
    {
        HandleDeath();
    }
}



void AACEnemyCharacter::HandleDeath()
{
    if (AACGameMode* GameMode = GetWorld()->GetAuthGameMode<AACGameMode>())
    {
        GameMode->OnEnemyKilled();
    }
    
    Destroy();
}


float AACEnemyCharacter::TakeDamage(
    float DamageAmount,
    FDamageEvent const& DamageEvent,
    AController* EventInstigator,
    AActor* DamageCauser)
{
    if (DamageAmount <= 0.0f || CurrentHealth <= 0.0f)
    {
        return 0.0f;
    }

    const float ActualDamage = FMath::Min(CurrentHealth, DamageAmount);
    CurrentHealth -= ActualDamage;

    if (CurrentHealth <= 0.0f)
    {
        HandleDeath();
    }

    return ActualDamage;
}


void AACEnemyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AACEnemyCharacter, CurrentHealth);
}


void AACEnemyCharacter::TryAttackPlayer()
{
    AACCharacter* TargetCharacter = FindClosestTarget();

    if (!TargetCharacter || CurrentHealth <= 0.0f)
    {
        return;
    }
    
    const float DistanceToPlayer = FVector::Dist(GetActorLocation(), TargetCharacter->GetActorLocation());
    const float CurrentTime = GetWorld()->GetTimeSeconds();
    
    if (DistanceToPlayer > AttackRange)
    {
        return;
    }
    
    if (CurrentTime - LastAttackTime < AttackCooldown)
    {
        return;
    }

    LastAttackTime = CurrentTime;
    
    TargetCharacter->TakeDamage(AttackDamage, FDamageEvent(), GetController(), this);

    MulticastPlayAttackAnimation();
}


AACCharacter* AACEnemyCharacter::FindClosestTarget() const
{
    TArray<AActor*> FoundPlayers;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AACCharacter::StaticClass(), FoundPlayers);

    AACCharacter* ClosestCharacter = nullptr;
    float ClosestDistanceSq = TNumericLimits<float>::Max();

    for (AActor* Actor : FoundPlayers)
    {
        AACCharacter* Character = Cast<AACCharacter>(Actor);

        if (!Character || Character->IsDead())
        {
            continue;
        }

        const float DistanceSq = FVector::DistSquared(GetActorLocation(), Character->GetActorLocation());

        if (DistanceSq < ClosestDistanceSq)
        {
            ClosestDistanceSq = DistanceSq;
            ClosestCharacter = Character;
        }
    }

    return ClosestCharacter;
}


void AACEnemyCharacter::PlayWalkAnimation()
{
    if (GetMesh() && WalkAnimation)
    {
        GetMesh()->PlayAnimation(WalkAnimation, true);
    }
}


void AACEnemyCharacter::MulticastPlayAttackAnimation_Implementation()
{
    if (!GetMesh() || !AttackAnimation)
    {
        return;
    }

    GetMesh()->PlayAnimation(AttackAnimation, false);

    GetWorldTimerManager().SetTimer(
        AttackAnimationTimerHandle,
        this,
        &AACEnemyCharacter::PlayWalkAnimation,
        0.6f,
        false
    );
}

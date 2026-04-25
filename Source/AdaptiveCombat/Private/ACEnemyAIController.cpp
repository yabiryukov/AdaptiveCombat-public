#include "ACEnemyAIController.h"
#include "Kismet/GameplayStatics.h"
#include "ACCharacter.h"
#include "GameFramework/Character.h"


AACEnemyAIController::AACEnemyAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}


void AACEnemyAIController::BeginPlay()
{
    Super::BeginPlay();
}


void AACEnemyAIController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    APawn* ControlledPawn = GetPawn();

    if (!ControlledPawn)
    {
        return;
    }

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

        const float DistanceSq = FVector::DistSquared(ControlledPawn->GetActorLocation(), Character->GetActorLocation());
        
        if (DistanceSq < ClosestDistanceSq)
        {
            ClosestDistanceSq = DistanceSq;
            ClosestCharacter = Character;
        }
    }

    if (!ClosestCharacter)
    {
        return;
    }

    MoveToActor(ClosestCharacter, 100.0f);
}



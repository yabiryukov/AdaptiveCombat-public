#include "ACGameMode.h"
#include "ACCharacter.h"
#include "ACGameState.h"
#include "ACPlayerState.h"
#include "ACEnemyCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "ACGameState.h"
#include "Math/UnrealMathUtility.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"

AACGameMode::AACGameMode()
{
    DefaultPawnClass = AACCharacter::StaticClass();
    GameStateClass = AACGameState::StaticClass();
    PlayerStateClass = AACPlayerState::StaticClass();
    
    EnemySpawnPointTag = TEXT("EnemySpawn");
    
    InitialEnemiesPerWave = 3;
    CurrentWave = 0;
    AliveEnemies = 0;
    
    MaxWaves = 5;
    
    CurrentWaveEnemySpeed = 250.0f;
}


void AACGameMode::BeginPlay()
{
    Super::BeginPlay();

    StartWave();
}


void AACGameMode::StartWave()
{
    if (CurrentWave >= MaxWaves)
    {
        EndMatch(true);
        return;
    }
    
    if (!EnemyClass)
    {
        return;
    }

    CurrentWave++;
    AliveEnemies = 0;

    if (AACGameState* ACGameState = GetGameState<AACGameState>())
    {
        ACGameState->SetCurrentWave(CurrentWave);
        ACGameState->SetAliveEnemies(AliveEnemies);
    }
    
    const int32 EnemiesToSpawn = CalculateWaveEnemyCount();

    CurrentWaveEnemySpeed = CalculateEnemyMoveSpeed();
    
    const float AverageHealthPercent = GetAveragePlayerHealthPercent();

    for (int32 i = 0; i < EnemiesToSpawn; ++i)
    {
        SpawnEnemy();
    }
}


void AACGameMode::SpawnEnemy()
{
    TArray<AActor*> FoundSpawnPoints;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATargetPoint::StaticClass(), FoundSpawnPoints);

    TArray<AActor*> ValidSpawnPoints;

    for (AActor* Actor : FoundSpawnPoints)
    {
        if (Actor && Actor->ActorHasTag(EnemySpawnPointTag))
        {
            ValidSpawnPoints.Add(Actor);
        }
    }

    if (ValidSpawnPoints.Num() == 0)
    {
        return;
    }

    const int32 RandomIndex = FMath::RandRange(0, ValidSpawnPoints.Num() - 1);
    AActor* SelectedSpawnPoint = ValidSpawnPoints[RandomIndex];

    AACEnemyCharacter* SpawnedEnemy = GetWorld()->SpawnActor<AACEnemyCharacter>(
        EnemyClass,
        SelectedSpawnPoint->GetActorLocation(),
        SelectedSpawnPoint->GetActorRotation()
    );

    if (SpawnedEnemy)
    {
        AliveEnemies++;

        if (GetWorld() && SpawnedEnemy->GetCharacterMovement())
        {
            SpawnedEnemy->GetCharacterMovement()->MaxWalkSpeed = CurrentWaveEnemySpeed;
        }
        
        if (AACGameState* ACGameState = GetGameState<AACGameState>())
        {
            ACGameState->SetAliveEnemies(AliveEnemies);
        }
    }
}


void AACGameMode::OnEnemyKilled()
{
    AliveEnemies--;

    if (AACGameState* ACGameState = GetGameState<AACGameState>())
    {
        ACGameState->SetAliveEnemies(AliveEnemies);
    }

    if (AliveEnemies <= 0)
    {
        GetWorldTimerManager().SetTimer(
            NextWaveTimerHandle,
            this,
            &AACGameMode::StartWave,
            3.0f,
            false
        );
    }
}


float AACGameMode::GetAveragePlayerHealthPercent() const
{
    TArray<AActor*> FoundPlayers;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AACCharacter::StaticClass(), FoundPlayers);

    if (FoundPlayers.Num() == 0)
    {
        return 1.0f;
    }

    float TotalHealthPercent = 0.0f;
    int32 ValidPlayers = 0;

    for (AActor* Actor : FoundPlayers)
    {
        if (const AACCharacter* Character = Cast<AACCharacter>(Actor))
        {
            const float MaxHealth = Character->GetMaxHealth();

            if (MaxHealth > 0.0f)
            {
                TotalHealthPercent += Character->GetCurrentHealth() / MaxHealth;
                ValidPlayers++;
            }
        }
    }

    if (ValidPlayers == 0)
    {
        return 1.0f;
    }

    return TotalHealthPercent / ValidPlayers;
}


int32 AACGameMode::CalculateWaveEnemyCount() const
{
    int32 EnemyCount = InitialEnemiesPerWave + (CurrentWave - 1);

    const float AverageHealthPercent = GetAveragePlayerHealthPercent();

    if (AverageHealthPercent < 0.2f)
    {
        EnemyCount -= 2;
    }
    else if (AverageHealthPercent < 0.5f)
    {
        EnemyCount -= 1;
    }
    else if (AverageHealthPercent > 0.9f)
    {
        EnemyCount += 2;
    }
    else if (AverageHealthPercent > 0.75f)
    {
        EnemyCount += 1;
    }

    return FMath::Max(1, EnemyCount);
}


bool AACGameMode::AreAllPlayersDead() const
{
    TArray<AActor*> FoundPlayers;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AACCharacter::StaticClass(), FoundPlayers);

    if (FoundPlayers.Num() == 0)
    {
        return false;
    }

    for (AActor* Actor : FoundPlayers)
    {
        if (const AACCharacter* Character = Cast<AACCharacter>(Actor))
        {
            if (!Character->IsDead())
            {
                return false;
            }
        }
    }

    return true;
}


void AACGameMode::EndMatch(bool bVictory)
{
    if (AACGameState* ACGameState = GetGameState<AACGameState>())
    {
        ACGameState->SetMatchState(bVictory ? EACMatchState::Victory : EACMatchState::Defeat);
    }

    GetWorldTimerManager().ClearTimer(NextWaveTimerHandle);

    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (APlayerController* PlayerController = It->Get())
        {
            if (APawn* Pawn = PlayerController->GetPawn())
            {
                Pawn->DisableInput(PlayerController);
            }
        }
    }

    GetWorldTimerManager().SetTimer(
        RestartLevelTimerHandle,
        this,
        &AACGameMode::RestartCurrentLevel,
        5.0f,
        false
    );
}


void AACGameMode::RestartCurrentLevel()
{
    GetWorld()->ServerTravel(GetWorld()->GetName(), false);
}


float AACGameMode::CalculateEnemyMoveSpeed() const
{
    float EnemySpeed = 250.0f;

    const float AverageHealthPercent = GetAveragePlayerHealthPercent();

    if (AverageHealthPercent < 0.2f)
    {
        EnemySpeed = 180.0f;
    }
    else if (AverageHealthPercent < 0.5f)
    {
        EnemySpeed = 220.0f;
    }
    else if (AverageHealthPercent > 0.9f)
    {
        EnemySpeed = 340.0f;
    }
    else if (AverageHealthPercent > 0.75f)
    {
        EnemySpeed = 300.0f;
    }

    return EnemySpeed;
}

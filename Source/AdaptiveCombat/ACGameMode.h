#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Engine/TargetPoint.h"
#include "ACGameMode.generated.h"

class AACEnemyCharacter;

UCLASS()
class ADAPTIVECOMBAT_API AACGameMode : public AGameModeBase
{
    GENERATED_BODY()
    
public:
    AACGameMode();
    
    void OnEnemyKilled();
    
    bool AreAllPlayersDead() const;
    void EndMatch(bool bVictory);
    
protected:
    UPROPERTY(EditDefaultsOnly, Category = "Spawning")
    TSubclassOf<class AACEnemyCharacter> EnemyClass;
    
    UPROPERTY(EditDefaultsOnly, Category = "Spawning")
    FName EnemySpawnPointTag;
    
    virtual void BeginPlay() override;
    
    UPROPERTY(EditDefaultsOnly, Category = "Waves")
    int32 InitialEnemiesPerWave;

    UPROPERTY(VisibleAnywhere, Category = "Waves")
    int32 CurrentWave;

    UPROPERTY(VisibleAnywhere, Category = "Waves")
    int32 AliveEnemies;

    FTimerHandle NextWaveTimerHandle;

    void StartWave();
    void SpawnEnemy();
    
    int32 CalculateWaveEnemyCount() const;
    float GetAveragePlayerHealthPercent() const;
    
    UPROPERTY(EditDefaultsOnly, Category = "Match")
    int32 MaxWaves;
    
    FTimerHandle RestartLevelTimerHandle;

    void RestartCurrentLevel();
    
    float CalculateEnemyMoveSpeed() const;
    
    UPROPERTY(VisibleAnywhere, Category = "Waves")
    float CurrentWaveEnemySpeed;
};

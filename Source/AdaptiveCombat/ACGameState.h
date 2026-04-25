#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Net/UnrealNetwork.h"
#include "ACGameState.generated.h"


UENUM(BlueprintType)
enum class EACMatchState : uint8
{
    InProgress UMETA(DisplayName = "In Progress"),
    Victory UMETA(DisplayName = "Victory"),
    Defeat UMETA(DisplayName = "Defeat")
};


UCLASS()
class ADAPTIVECOMBAT_API AACGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
    AACGameState();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintPure, Category = "Wave")
    int32 GetCurrentWave() const;

    UFUNCTION(BlueprintPure, Category = "Wave")
    int32 GetAliveEnemies() const;

    void SetCurrentWave(int32 NewWave);
    void SetAliveEnemies(int32 NewAliveEnemies);
    
    UFUNCTION(BlueprintPure, Category = "Match")
    EACMatchState GetMatchState() const;

    void SetMatchState(EACMatchState NewMatchState);
    
protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated, Category = "Wave")
    int32 CurrentWave;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated, Category = "Wave")
    int32 AliveEnemies;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated, Category = "Match")
    EACMatchState MatchState;
};

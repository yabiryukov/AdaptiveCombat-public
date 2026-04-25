#include "ACGameState.h"
#include "Net/UnrealNetwork.h"


AACGameState::AACGameState()
{
    CurrentWave = 0;
    AliveEnemies = 0;
    
    MatchState = EACMatchState::InProgress;
}


void AACGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AACGameState, CurrentWave);
    DOREPLIFETIME(AACGameState, AliveEnemies);
    DOREPLIFETIME(AACGameState, MatchState);
}


int32 AACGameState::GetCurrentWave() const
{
    return CurrentWave;
}


int32 AACGameState::GetAliveEnemies() const
{
    return AliveEnemies;
}


void AACGameState::SetCurrentWave(int32 NewWave)
{
    CurrentWave = NewWave;
}

void AACGameState::SetAliveEnemies(int32 NewAliveEnemies)
{
    AliveEnemies = NewAliveEnemies;
}


EACMatchState AACGameState::GetMatchState() const
{
    return MatchState;
}


void AACGameState::SetMatchState(EACMatchState NewMatchState)
{
    MatchState = NewMatchState;
}


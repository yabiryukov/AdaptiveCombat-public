#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ACEnemyAIController.generated.h"


UCLASS()
class ADAPTIVECOMBAT_API AACEnemyAIController : public AAIController
{
	GENERATED_BODY()
	
public:
    AACEnemyAIController();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
};

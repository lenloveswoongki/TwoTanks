

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "Service_RotateToTarget.generated.h"

/**
 * This service handles the rotation of the turrets towards a player or target
 */
UCLASS()
class TWOTANKS_API UService_RotateToTarget : public UBTService
{
	GENERATED_BODY()

public:
	UService_RotateToTarget();

	/** Set here the BlackBoard Key that represents the ActorTarget */
	UPROPERTY(EditAnywhere, Category= "Blackboard")
	FBlackboardKeySelector TargetActorKey;

protected:

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	
	void RotateTowards(UBehaviorTreeComponent& OwnerComp, float DeltaSeconds);
};

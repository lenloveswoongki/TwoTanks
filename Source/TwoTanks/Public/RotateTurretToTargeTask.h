// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "RotateTurretToTargeTask.generated.h"

/**
 * 
 */
UCLASS()
class TWOTANKS_API UBTTask_RotateTurretToTargetTask : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_RotateTurretToTargetTask();

	UPROPERTY(EditAnywhere, Category= "Blackboard")
	struct FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Rotate")
	float AcceptableYawError = 2.f;

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	
};

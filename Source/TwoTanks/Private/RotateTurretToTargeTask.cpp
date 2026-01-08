// Fill out your copyright notice in the Description page of Project Settings.


#include "RotateTurretToTargeTask.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "TwoTanks/ShootComponent.h"

UBTTask_RotateTurretToTargetTask::UBTTask_RotateTurretToTargetTask()
{
	NodeName = TEXT("Rotate Turret To Target");
	bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_RotateTurretToTargetTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::InProgress;
}

void UBTTask_RotateTurretToTargetTask::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	const AAIController* AI = OwnerComp.GetAIOwner();

	if (!AI)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}
	
	const AActor* TargetActor = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(TargetActorKey.SelectedKeyName));
	if (!TargetActor)
		{
			FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
		}

	const UShootComponent* ShootComponent= AI->GetPawn()->GetComponentByClass<UShootComponent>();
	UStaticMeshComponent* TurretMesh = ShootComponent->GetTurretMesh();

	if (!TurretMesh)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	FVector Direction = (TargetActor->GetActorLocation() - TurretMesh->GetComponentLocation());
	Direction.Z = 0.f;

	if (Direction.IsNearlyZero())
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}
	
	const FRotator CurrentRotation = TurretMesh->GetComponentRotation();
	const FRotator TargetRotation = Direction.Rotation();

	TurretMesh->SetWorldRotation(FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, ShootComponent->GetTurretRotationSpeed()));

	FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
}


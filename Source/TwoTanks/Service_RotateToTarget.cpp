// Fill out your copyright notice in the Description page of Project Settings.


#include "Service_RotateToTarget.h"

#include "AIController.h"
#include "ShootComponent.h"
#include "ShootingEnemy.h"
#include "BehaviorTree/BlackboardComponent.h"

UService_RotateToTarget::UService_RotateToTarget()
{
	NodeName = "RotateToTarget";

	Interval = 0.02f;
	RandomDeviation = 0.0f; 
}

void UService_RotateToTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	RotateTowards(OwnerComp, DeltaSeconds);
}
void UService_RotateToTarget::RotateTowards(UBehaviorTreeComponent& OwnerComp, float DeltaSeconds)
{
	AAIController* Controller = OwnerComp.GetAIOwner();
	if (Controller == nullptr)
		return;

	APawn* Pawn = Controller->GetPawn();
	if (Pawn == nullptr)
		return;

	UShootComponent* ShootComponent = nullptr;


	// If the controller is a AShootingEnemy we get the property from there, if not then we find it
	if (AShootingEnemy* ShootingEnemy = Cast<AShootingEnemy>(Pawn))
	{
		ShootComponent = ShootingEnemy->GetShootComponent();
	}
	else
	{
		ShootComponent = Pawn->GetComponentByClass<UShootComponent>();
	}
	
	if (!ShootComponent)
		return;
	
	UStaticMeshComponent* TurretMesh = ShootComponent->GetTurretMesh();
	if (!TurretMesh)
		return;
	
	const UBlackboardComponent* BB = Controller->GetBlackboardComponent();
	if (!BB)
		return;
	
	const AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetActorKey.SelectedKeyName));
	if (!TargetActor)
		return;

	
	// Get direction to the target actor and aplly the rotation 
	FVector Direction = TargetActor->GetActorLocation() - TurretMesh->GetComponentLocation();
	Direction.Z = 0.f;

	if (!Direction.IsZero())
	{
		const FRotator CurrentRotation = TurretMesh->GetComponentRotation();
		const FRotator TargetRotation = Direction.Rotation();

		TurretMesh->SetWorldRotation(FMath::RInterpTo(CurrentRotation,
													TargetRotation,
													DeltaSeconds,
													ShootComponent->GetTurretRotationSpeed()));
	}
}

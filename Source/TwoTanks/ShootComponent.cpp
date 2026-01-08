// Fill out your copyright notice in the Description page of Project Settings.


#include "ShootComponent.h"

// Sets default values for this component's properties
UShootComponent::UShootComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}



void UShootComponent::Shoot(AActor* Target)
{
	if (Target)
	{
		// const FVector Direction = Target->GetActorLocation() - GetOwner()->GetActorLocation();
	
		if (ABulletActor* CurrentBullet = Cast<ABulletActor>(Pool->GetActor()))
		{
			CurrentBullet->SetLifeTime(BulletsLifeTime);
			CurrentBullet->SetSpeed(BulletsSpeed);
			CurrentBullet->SetActorLocationAndRotation(BulletSpawnPoint->GetComponentLocation(), BulletSpawnPoint->GetComponentRotation());
			CurrentBullet->ActivateActor();
		}
	}
}

void UShootComponent::StartShootingTask(AActor* Target)
{
	FTimerHandle TimerHandle;
	FTimerDelegate ShootFunction;
	ShootFunction.BindUFunction(this, FName("Shoot"), Target);
	
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, ShootFunction, ShootingDelay, true);
}

void UShootComponent::StopShootingTask()
{
	GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
}

void UShootComponent::Initialize(UStaticMeshComponent* InTurretMesh, UArrowComponent* InBulletSpawnPoint, UPool* InPool)
{
	TurretMesh = InTurretMesh;
	BulletSpawnPoint = InBulletSpawnPoint;
	Pool = InPool;
}


// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletActor.h"

ABulletActor::ABulletActor()
{
	PrimaryActorTick.bCanEverTick = false;

	ProjectileComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComponent"));
}

void ABulletActor::ActivateActor()
{
	Super::ActivateActor();
	if (ProjectileComponent)
	{
		ProjectileComponent->Activate();
		ProjectileComponent->Velocity = GetActorForwardVector() * BulletSpeed;
	}
}

void ABulletActor::DeactivateActor()
{
	GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
	if (ProjectileComponent)
	{
		ProjectileComponent->Deactivate();
	}
	Super::DeactivateActor();
}

void ABulletActor::Spawning(AActor* ParamOwner)
{
	Super::Spawning(ParamOwner);

	bool bOwnerIsAPlayer = ParamOwner && ParamOwner->ActorHasTag("Player");
	
	if (CollisionComponent)
	{
			CollisionComponent->SetCollisionProfileName(bOwnerIsAPlayer ? FName("IgnorePlayers") : FName("IgnoreEnemy"));
	}
}

void ABulletActor::StartDestructionCountdown()
{
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ABulletActor::DeactivateActor, LifeTime, false);
}


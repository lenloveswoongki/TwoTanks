// Fill out your copyright notice in the Description page of Project Settings.


#include "PoolableActor.h"

APoolableActor::APoolableActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

void APoolableActor::Spawning(AActor* ParamOwner)
{
	PoolOwner = ParamOwner;
	OnSpawn();
}

void APoolableActor::ActivateActor()
{
	SetActorEnableCollision(true);
	SetActorHiddenInGame(false);
	bIsActive = true;
}

void APoolableActor::DeactivateActor()
{
	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
	bIsActive = false;
	UnSpawn();
}

void APoolableActor::UnSpawn()
{
	OnUnspawn.Broadcast(this);
}

void APoolableActor::OnSpawn_Implementation()
{
}

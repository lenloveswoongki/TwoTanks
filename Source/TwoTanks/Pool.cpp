// Fill out your copyright notice in the Description page of Project Settings.

#include "Pool.h"
#include "Engine/Engine.h"


// Sets default values for this component's properties
UPool::UPool()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPool::InitializePool(TSubclassOf<APoolableActor> PoolableActor, int32 PoolSize, AActor* PoolOwner)
{
	if (GetWorld() && PoolableActor && PoolOwner)
	{
		PoolableActors.Empty();
		PoolableActors.Reserve(PoolSize);

		for (int32 i = 0; i < PoolSize; i++)
		{
			APoolableActor* IndexActor = GetWorld()->SpawnActor<APoolableActor>(PoolableActor);
			IndexActor->Spawning(PoolOwner);
			IndexActor->DeactivateActor();
			IndexActor->OnUnspawn.AddUObject(this, &UPool::ReturnActor);
			PoolableActors.Add(IndexActor);
		}
	}
}

void UPool::ReturnActor(APoolableActor* PoolableActor)
{
	PoolableActors.Add(PoolableActor);
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("Actor returned"));
}

APoolableActor* UPool::GetActor()
{
	if (!PoolableActors.IsEmpty())
	{
		return PoolableActors.Pop();
	}
	else
	{
		return nullptr;
	}
}




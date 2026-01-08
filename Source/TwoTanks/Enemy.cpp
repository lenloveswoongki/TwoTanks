// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"

// Sets default values
AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(FName("HealthComponent"));
}

void AEnemy::Move()
{
}

void AEnemy::Attack()
{
}

void AEnemy::SetNewTarget(ATank* NewTarget)
{
	CurrentTarget = NewTarget;
}

void AEnemy::ClearTarget()
{
	CurrentTarget = nullptr;
}



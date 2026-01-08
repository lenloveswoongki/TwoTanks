// Fill out your copyright notice in the Description page of Project Settings.


#include "ShootingEnemy.h"

AShootingEnemy::AShootingEnemy()
{
	ShootComponent = CreateDefaultSubobject<UShootComponent>(FName("ShootComponent"));
}

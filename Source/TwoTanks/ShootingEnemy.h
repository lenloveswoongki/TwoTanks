// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BulletActor.h"
#include "Enemy.h"
#include "Pool.h"
#include "ShootComponent.h"
#include "Components/ArrowComponent.h"
#include "ShootingEnemy.generated.h"

/**
 * 
 */
UCLASS()
class TWOTANKS_API AShootingEnemy : public AEnemy
{
	GENERATED_BODY()

public:
	AShootingEnemy();
	
	UFUNCTION(BlueprintCallable)
	UShootComponent* GetShootComponent() {return ShootComponent; }
	
protected:
	
	UPROPERTY(BlueprintReadWrite, Category= "Attack")
	UShootComponent* ShootComponent;
};

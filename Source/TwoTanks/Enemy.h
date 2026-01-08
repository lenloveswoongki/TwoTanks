// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HealthComponent.h"
#include "Tank.h"
#include "GameFramework/Character.h"
#include "Enemy.generated.h"

UCLASS()
class TWOTANKS_API AEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy();

	UPROPERTY(BlueprintReadOnly, Category= "Enemy")
	ATank* CurrentTarget;

protected:

	UFUNCTION(BlueprintCallable, Category = "Movement")
	virtual void Move();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	virtual void Attack();

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void SetNewTarget(ATank* NewTarget);

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void ClearTarget();
	
	UPROPERTY(BlueprintReadWrite, Category = "Movement")
	FVector TargetDirection;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Movement")
	UHealthComponent* HealthComponent;

};

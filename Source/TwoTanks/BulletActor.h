// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PoolableActor.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "BulletActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBulletDestruction);

/**
 * 
 */
UCLASS()
class TWOTANKS_API ABulletActor : public APoolableActor
{
	GENERATED_BODY()

public:

	ABulletActor();
	
	UFUNCTION(BlueprintCallable, Category = "Bullet")
	void SetLifeTime(float NewLifeTime);

	UFUNCTION(BlueprintCallable, Category = "Bullet")
	void SetSpeed(float NewSpeed);
	
	UFUNCTION()
	void StartDestructionCountdown();

	virtual void ActivateActor() override;
	
	virtual void DeactivateActor() override;


protected:

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Bullet")
	UProjectileMovementComponent* ProjectileComponent;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Bullet")
	float LifeTime;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Bullet")
	float BulletDamage;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Bullet")
	float BulletSpeed;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Bullet")
	USphereComponent* CollisionComponent;
	
	UPROPERTY(BlueprintAssignable, Category="Bullet")
	FOnBulletDestruction OnBulletDestruction;

	//Functions
	
	virtual void Spawning(AActor* ParamOwner) override;
	
};

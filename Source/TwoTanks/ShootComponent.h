// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BulletActor.h"
#include "Enemy.h"
#include "Pool.h"
#include "Components/ArrowComponent.h"
#include "ShootComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TWOTANKS_API UShootComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UShootComponent();

public:
	
	UFUNCTION(BlueprintCallable, Category = "Attack")
	virtual void Shoot(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "Attack")
	virtual void StartShootingTask(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "Attack")
	virtual void StopShootingTask();

	UFUNCTION(BlueprintCallable, Category = "Attack")
	virtual void Initialize
	(UStaticMeshComponent* InTurretMesh,
	UArrowComponent* InBulletSpawnPoint,
		UPool* InPool);

	inline UStaticMeshComponent* GetTurretMesh() const { return TurretMesh; }

	inline float GetTurretRotationSpeed() const { return TurretRotationSpeed; }
	
protected:
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	float ShootingDelay;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	UStaticMeshComponent* TurretMesh;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	UArrowComponent* BulletSpawnPoint;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	float TurretRotationSpeed;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	float BulletsLifeTime;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	float BulletsSpeed;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	UPool* Pool;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack")
	int32 BulletPoolSize;
		
};

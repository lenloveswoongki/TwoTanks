// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "Pool.h"
#include "Components/ArrowComponent.h"
#include "Tank.generated.h"

UCLASS()
class TWOTANKS_API ATank : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATank();

protected:

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void Move(FVector2D Input);

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void Sprint();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void RotateTurret(float Input);
	
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Shoot();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Shield();

	// Properties

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Turret")
	float TurretRotationSpeed;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Turret")
	float BodyRotationSpeed;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Turret")
	UStaticMeshComponent* TurretMesh;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Turret")
	UPool* TurretPool;	

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Turret")
	UArrowComponent* BulletsSpawnPoint;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Turret")
	UStaticMeshComponent* BodyMesh;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Camera")
	UCameraComponent* MainCamera;



private:

	UFUNCTION()
	void RotateBody(FVector Direction);
};

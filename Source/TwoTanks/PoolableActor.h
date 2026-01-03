// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PoolableActor.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnUnspawn, APoolableActor*);


UCLASS()
class TWOTANKS_API APoolableActor : public AActor
{
	GENERATED_BODY()

public:

	APoolableActor();

	UFUNCTION()
	virtual void Spawning(AActor* ParamOwner);
	
	UFUNCTION(BlueprintCallable, Category= "Pool")
	virtual void ActivateActor();

	UFUNCTION(BlueprintCallable, Category= "Pool")
	virtual void DeactivateActor();

	UFUNCTION(BlueprintCallable, Category= "Pool")
	virtual void UnSpawn();

	UFUNCTION(BlueprintNativeEvent, Category= "Pool")
	void OnSpawn();
	
    UPROPERTY(BlueprintReadOnly, Category= "Pool")
	bool bIsActive;
	
	FOnUnspawn OnUnspawn;

protected:
	
	UPROPERTY(BlueprintReadOnly, Category= "Pool")
	AActor* PoolOwner;
	
};

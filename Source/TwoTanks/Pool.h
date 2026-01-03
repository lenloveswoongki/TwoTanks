// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PoolableActor.h"
#include "Components/ActorComponent.h"
#include "Pool.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TWOTANKS_API UPool : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPool();

protected:

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pool")
	TArray<APoolableActor*> PoolableActors;
	
public:
	
	UFUNCTION(BlueprintCallable, Category= "Pool")
	void InitializePool(TSubclassOf<APoolableActor> PoolableActor, int32 PoolSize, AActor* PoolOwner); // uwu

	UFUNCTION(BlueprintCallable, Category= "Pool")
	void ReturnActor(APoolableActor* PoolableActor);
	
	UFUNCTION(BlueprintCallable, Category= "Pool")
	APoolableActor* GetActor();
	
};

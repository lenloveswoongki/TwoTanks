// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHealthZero);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TWOTANKS_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

protected:

	UPROPERTY(EditAnywhere, Category = Health);
	int32 HealthPoints;

	UPROPERTY(EditAnywhere, Category = Health);
	int32 MaxHealthPoints;	

public:	

	UFUNCTION(BlueprintCallable, Category="Health")
	void TakeDamage(int32 DamageAmount);

	UFUNCTION(BlueprintCallable, Category="Health")
	void RecoverHealthPoints(int32 HealPoints);

	UFUNCTION(BlueprintCallable, Category="Health")
	int32 GetHealthPoints();

	UFUNCTION(BlueprintNativeEvent, Category="Health")
	void OnHealthEqualsZero();
	
	UFUNCTION(BlueprintNativeEvent, Category="Health")
	void OnHealthChanged();

	UPROPERTY(BlueprintAssignable, Category="Health")
	FOnHealthZero OnHealthZero;
};

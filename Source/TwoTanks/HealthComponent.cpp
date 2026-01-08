// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UHealthComponent::TakeDamage(int32 DamageAmount)
{
	HealthPoints -= DamageAmount;
	HealthPoints = FMath::Clamp(HealthPoints, 0, MaxHealthPoints);
	
	if (HealthPoints < 1)
	{
		OnHealthZero.Broadcast();
		OnHealthEqualsZero();
		return;
	}
	OnHealthChanged();
}

void UHealthComponent::RecoverHealthPoints(int32 HealPoints)
{
	HealthPoints += GetHealthPoints();
	HealthPoints = FMath::Clamp(HealthPoints, 0, MaxHealthPoints);

	OnHealthChanged();
}

int32 UHealthComponent::GetHealthPoints()
{
	return HealthPoints;
}

void UHealthComponent::OnHealthChanged_Implementation()
{
}

void UHealthComponent::OnHealthEqualsZero_Implementation()
{
}




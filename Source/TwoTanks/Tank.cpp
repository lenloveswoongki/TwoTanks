// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"

#include "Pool.h"
#include "PoolableActor.h"
#include "Components/ArrowComponent.h"

// Sets default values
ATank::ATank()
{
	PrimaryActorTick.bCanEverTick = false;

	if (TurretMesh)
	{
		TurretMesh->SetupAttachment(RootComponent);
		TurretMesh->SetUsingAbsoluteRotation(true);
	}
}

void ATank::Move(FVector2D Input)
{
	if (MainCamera)
	{
		FRotator CameraRotation = MainCamera->GetComponentRotation();
		CameraRotation.Pitch = 0.f;
		CameraRotation.Roll = 0.f;

		
		const FRotationMatrix CameraRotationMatrix = FRotationMatrix(CameraRotation);
		const FVector RightDirection = CameraRotationMatrix.GetUnitAxis(EAxis::Y) * Input.X;
		const FVector ForwardDirection = CameraRotationMatrix.GetUnitAxis(EAxis::X) * Input.Y;
		FVector Direction = (RightDirection + ForwardDirection);

		if (!Direction.IsNearlyZero())
		{
			Direction = Direction.GetSafeNormal();
			AddMovementInput(Direction);
			GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Yellow, FString::Printf(TEXT("Dir: %s - Mag: %f"), *Direction.ToString(), Direction.Size()));
			GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Cyan, FString::Printf(TEXT("Input: %s"), *Input.ToString()));
			// Rotation

			const FRotator CurrentRotation = GetActorRotation();
			const FRotator TargetRotation = Direction.Rotation();

			RotateBody(Direction);
			const FRotator AppliedRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, GetWorld()->GetDeltaSeconds(), 10.f);
			SetActorRotation(AppliedRotation);
		}
	}
}

void ATank::Sprint()
{
}

void ATank::RotateTurret(float Input)
{
	if (TurretMesh && Input != 0.f)
	{
		FRotator Rotation = TurretMesh->GetComponentRotation();
		Rotation.Pitch = 0.f;
		Rotation.Roll = 0.f;
		
		Rotation.Yaw += Input * TurretRotationSpeed * GetWorld()->GetDeltaSeconds();


		TurretMesh->SetWorldRotation(Rotation);
	}
}

void ATank::Shoot()
{
	if (TurretPool && BulletsSpawnPoint)
	{
		if (APoolableActor* Bullet = TurretPool->GetActor())
		{
			Bullet->SetActorLocation(BulletsSpawnPoint->GetComponentLocation());
			Bullet->SetActorRotation(BulletsSpawnPoint->GetComponentRotation());
			Bullet->ActivateActor();
		}
	}
}

void ATank::Shield()
{
}

void ATank::RotateBody(FVector Direction)
{
	if (BodyMesh)
	{
		const FRotator DirectionRotation = Direction.Rotation();
		const FRotator CurrentRotation = BodyMesh->GetComponentRotation();

		FRotator TargetRotation = FMath::RInterpTo(CurrentRotation, DirectionRotation, GetWorld()->GetDeltaSeconds(), BodyRotationSpeed);
		TargetRotation.Pitch = CurrentRotation.Pitch;
		TargetRotation.Roll = CurrentRotation.Roll;
		
		BodyMesh->SetWorldRotation(TargetRotation);
	}
}

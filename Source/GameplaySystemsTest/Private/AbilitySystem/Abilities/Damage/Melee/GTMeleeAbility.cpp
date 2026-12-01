// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Damage/Melee/GTMeleeAbility.h"

#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"

void UGTMeleeAbility::StartTraceDuringAnimation(FName StartSocketName, FName EndSocketName, FName RotationSocketName)
{
	TraceStartSocketName = StartSocketName;
	TraceEndSocketName = EndSocketName;
	TraceRotationSocketName = RotationSocketName;

	FTimerDelegate TimerDel;
	TimerDel.BindUObject(this, &UGTMeleeAbility::PerformAnimationTrace);

	GetWorld()->GetTimerManager().SetTimer(TraceTimerHandle, TimerDel, TraceInterval, true);
}

void UGTMeleeAbility::StopTraceDuringAnimation()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TraceTimerHandle);
	}
}

void UGTMeleeAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	StopTraceDuringAnimation();
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGTMeleeAbility::PerformAnimationTrace()
{
	if (!CurrentActorInfo || !CurrentActorInfo->AvatarActor.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("UGTMeleeAbility::PerformAnimationTrace - Invalid ActorInfo or AvatarActor."));
		return;
	}

	AActor* AvatarActor = CurrentActorInfo->AvatarActor.Get();
	USkeletalMeshComponent* SkeletalComp = AvatarActor->FindComponentByClass<USkeletalMeshComponent>();
	if (!SkeletalComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("UGTMeleeAbility::PerformAnimationTrace - AvatarActor does not have a SkeletalMeshComponent."));
		return;
	}

	// Retrieve updated socket locations and rotation during animation
	FVector TraceStartSocketLocation = SkeletalComp->GetSocketLocation(TraceStartSocketName);
	FVector TraceEndSocketLocation = SkeletalComp->GetSocketLocation(TraceEndSocketName);
	FQuat ShapeRotation = SkeletalComp->GetSocketQuaternion(TraceRotationSocketName);

	TArray<FHitResult> OutResults;
	double WeaponDistance = FVector::Distance(TraceStartSocketLocation, TraceEndSocketLocation);
	FVector TraceHalfExtent = { CollisionShapeLength, CollisionShapeLength, WeaponDistance / 2 };
	FCollisionShape TraceShape = FCollisionShape::MakeBox(TraceHalfExtent);
	FCollisionQueryParams IgnoreParams(FName(TEXT("Ignore Params")), false, AvatarActor);
	IgnoreParams.AddIgnoredActor(AvatarActor);

	bool bHasFoundTargets = GetWorld()->SweepMultiByChannel(
		OutResults,
		TraceStartSocketLocation,
		TraceEndSocketLocation,
		ShapeRotation,
		ECC_GameTraceChannel1,
		TraceShape,
		IgnoreParams
	);

	if (bHasFoundTargets)
	{
		for (const FHitResult& HitResult : OutResults)
		{
			if (HitResult.GetActor())
			{
				SpawnImpactEffect(ImpactEffect, HitResult.ImpactPoint, HitResult.ImpactNormal.Rotation());
			}
		}
	}

	if (bDebugMode)
	{
		const int32 NumSteps = 10;
		for (int32 i = 0; i <= NumSteps; ++i)
		{
			float Alpha = static_cast<float>(i) / static_cast<float>(NumSteps);
			FVector DebugPoint = FMath::Lerp(TraceStartSocketLocation, TraceEndSocketLocation, Alpha);

			UKismetSystemLibrary::DrawDebugBox(
				GetWorld(),
				DebugPoint,
				TraceShape.GetExtent(),
				bHasFoundTargets ? FLinearColor::Green : FLinearColor::Red,
				ShapeRotation.Rotator(),
				1.f,
				2.f
			);
		}
	}
}

void UGTMeleeAbility::SpawnImpactEffect(UNiagaraSystem* Effect, FVector ImpactPoint, FRotator Rotation)
{
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), Effect, ImpactPoint, Rotation, FVector(1.f), true);
}

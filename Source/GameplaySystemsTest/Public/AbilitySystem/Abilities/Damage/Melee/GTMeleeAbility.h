// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/Damage/GTDamageAbility.h"
#include "GTMeleeAbility.generated.h"

class UNiagaraSystem;

UCLASS()
class GAMEPLAYSYSTEMSTEST_API UGTMeleeAbility : public UGTDamageAbility
{
	GENERATED_BODY()

public:
	FName TraceStartSocketName;
	FName TraceEndSocketName;
	FName TraceRotationSocketName;

	FTimerHandle TraceTimerHandle;

	float TraceInterval = 0.008f;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StartTraceDuringAnimation(FName StartSocketName, FName EndSocketName, FName RotationSocketName);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StopTraceDuringAnimation();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PerformAnimationTrace();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SpawnImpactEffect(UNiagaraSystem* Effect, FVector ImpactPoint, FRotator Rotation);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	UNiagaraSystem* ImpactEffect;

protected:
	/** Stops the weapon trace when the swing ends or is cancelled by the next combo attack. */
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

private:
	UPROPERTY(EditAnywhere)
	double CollisionShapeLength { 30.f };

	UPROPERTY(EditAnywhere)
	bool bDebugMode { false };
};

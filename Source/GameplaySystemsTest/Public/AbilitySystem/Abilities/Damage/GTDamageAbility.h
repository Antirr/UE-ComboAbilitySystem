// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GTGameplayAbility.h"
#include "GTDamageAbility.generated.h"

UCLASS()
class GAMEPLAYSYSTEMSTEST_API UGTDamageAbility : public UGTGameplayAbility
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	FGameplayTagContainer DamageTypes;
};

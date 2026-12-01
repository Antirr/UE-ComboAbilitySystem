// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GT_CombatComponent.generated.h"

class UAbilitySystemComponent;
class UAttackingData;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GAMEPLAYSYSTEMSTEST_API UGT_CombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGT_CombatComponent();

	UPROPERTY(BlueprintReadWrite, Category = "Combo")
	int32 ComboIndex;

	UPROPERTY(BlueprintReadWrite, Category = "Combo")
	bool bCanCombo;

	UFUNCTION(BlueprintCallable)
	void ActivateAttack(UAbilitySystemComponent* ASC, bool bIsHeavy);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	UAttackingData* AttackData;
};

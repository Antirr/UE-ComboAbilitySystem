// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/DataTable.h"
#include "GT_CombatComponent.generated.h"

class UAbilitySystemComponent;
class UAttackingData;
struct FAbilityStruct;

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

	/** Row picked by the last ActivateAttack (light, heavy or sneak), read by the Retrieve Combo Data task. */
	const FAbilityStruct* GetCurrentAttack() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	UAttackingData* AttackData;

private:
	void TryActivateCurrentAttack(UAbilitySystemComponent* ASC, bool bCancelActive);

	FDataTableRowHandle CurrentAttack;
};

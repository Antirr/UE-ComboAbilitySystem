// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AbilityTask_RetrievePlayMontage.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRetrieveComboData, UAnimMontage*, montage, float, playRate);

UCLASS()
class GAMEPLAYSYSTEMSTEST_API UAbilityTask_RetrievePlayMontage : public UAbilityTask
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FRetrieveComboData OnRetrievedComboData;

	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DisplayName = "Retrieve Combo Data", HidePin = "OwningAbility", DefaultToSelf = "OwningAbility"))
	static UAbilityTask_RetrievePlayMontage* RetrieveData(UGameplayAbility* OwningAbility);

protected:
	virtual void Activate() override;
};

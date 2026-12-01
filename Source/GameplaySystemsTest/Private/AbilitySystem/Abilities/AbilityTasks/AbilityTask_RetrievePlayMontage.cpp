// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/AbilityTasks/AbilityTask_RetrievePlayMontage.h"

#include "Data/StructsForAbilitySystem.h"
#include "Data/Combat/AttackingData.h"
#include "ISComps/GT_CombatComponent.h"

UAbilityTask_RetrievePlayMontage* UAbilityTask_RetrievePlayMontage::RetrieveData(UGameplayAbility* OwningAbility)
{
	UAbilityTask_RetrievePlayMontage* MyTask = NewAbilityTask<UAbilityTask_RetrievePlayMontage>(OwningAbility);
	return MyTask;
}

void UAbilityTask_RetrievePlayMontage::Activate()
{
	if (!Ability)
	{
		return;
	}

	AActor* OwnerActor = Ability->GetAvatarActorFromActorInfo();
	if (!OwnerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("OwnerActor is null in RetireveComboData task."));
		EndTask();
		return;
	}

	UGT_CombatComponent* ComboData = OwnerActor->FindComponentByClass<UGT_CombatComponent>();
	if (!ComboData)
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not retrieve ComboManager"));
		EndTask();
		return;
	}

	FAbilityStruct* AbilityData = ComboData->AttackData->LightAttacks[ComboData->ComboIndex].DataTable->FindRow<FAbilityStruct>(ComboData->AttackData->LightAttacks[ComboData->ComboIndex].RowName, TEXT("RetrieveAttackMontage"));
	if (!AbilityData)
	{
		UE_LOG(LogTemp, Warning, TEXT("AbilityData of ComboManager not found"));
		EndTask();
		return;
	}

	if (AbilityData->AbilityInfo.AnimMontage)
	{
		UAnimMontage* MontageForPlay = AbilityData->AbilityInfo.AnimMontage;
		float PlayRate = 1.2f;

		OnRetrievedComboData.Broadcast(MontageForPlay, PlayRate);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("could not find valid Anim montage for ComboData task"));
		EndTask();
		return;
	}
	EndTask();
}

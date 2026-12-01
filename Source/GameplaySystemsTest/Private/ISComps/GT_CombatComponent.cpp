// Fill out your copyright notice in the Description page of Project Settings.


#include "ISComps/GT_CombatComponent.h"

#include "AbilitySystemComponent.h"
#include "Data/StructsForAbilitySystem.h"
#include "Data/Combat/AttackingData.h"
#include "GameplaySystemsTest/GameplaySystemsTest.h"

UGT_CombatComponent::UGT_CombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UGT_CombatComponent::ActivateAttack(UAbilitySystemComponent* ASC, bool bIsHeavy)
{
	if (!ASC)
	{
		UE_LOG(LogTG, Error, TEXT("ASCto not valid"));
		return;
	}

	FAbilityStruct* AbilityInfoData;

	if (ASC->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag("State.Crouching")))
	{
		AbilityInfoData = AttackData->SneakAttack.DataTable->FindRow<FAbilityStruct>(AttackData->SneakAttack.RowName, TEXT(""));
		if (AttackData->SneakAttack.RowName.IsValid())
		{
			FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(AbilityInfoData->AbilityInfo.BaseAbility);
			if (Spec && Spec->IsActive())
			{
				ASC->CancelAbility(Spec->Ability);
			}
			ASC->TryActivateAbilityByClass(AbilityInfoData->AbilityInfo.BaseAbility);
		}
		return;
	}

	if (!bCanCombo)
	{
		ComboIndex = 0;
	}
	else
	{
		ComboIndex++;
		if (ComboIndex >= (bIsHeavy ? AttackData->HeavyAttacks.Num() : AttackData->LightAttacks.Num()))
		{
			ComboIndex = 0;
		}
	}

	AbilityInfoData = bIsHeavy ? AttackData->HeavyAttacks[ComboIndex].DataTable->FindRow<FAbilityStruct>(AttackData->HeavyAttacks[ComboIndex].RowName, TEXT("")) : AttackData->LightAttacks[ComboIndex].DataTable->FindRow<FAbilityStruct>(AttackData->LightAttacks[ComboIndex].RowName, TEXT(""));
	FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(AbilityInfoData->AbilityInfo.BaseAbility);
	if (Spec && Spec->IsActive() && bCanCombo)
	{
		ASC->CancelAbility(Spec->Ability);
	}
	ASC->TryActivateAbilityByClass(AbilityInfoData->AbilityInfo.BaseAbility);
}

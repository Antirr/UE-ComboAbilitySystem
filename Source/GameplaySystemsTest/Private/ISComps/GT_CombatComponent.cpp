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
	if (!ASC || !AttackData)
	{
		UE_LOG(LogTG, Error, TEXT("ActivateAttack: missing ASC or AttackData on %s"), *GetNameSafe(GetOwner()));
		return;
	}

	if (ASC->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag("State.Crouching")))
	{
		CurrentAttack = AttackData->SneakAttack;
		TryActivateCurrentAttack(ASC, true);
		return;
	}

	const TArray<FDataTableRowHandle>& Chain = bIsHeavy ? AttackData->HeavyAttacks : AttackData->LightAttacks;
	if (Chain.IsEmpty())
	{
		UE_LOG(LogTG, Warning, TEXT("ActivateAttack: %s has no %s attacks"), *GetNameSafe(AttackData), bIsHeavy ? TEXT("heavy") : TEXT("light"));
		return;
	}

	// Advance while the combo window is open, otherwise start the chain over.
	ComboIndex = (bCanCombo && ComboIndex + 1 < Chain.Num()) ? ComboIndex + 1 : 0;
	CurrentAttack = Chain[ComboIndex];
	TryActivateCurrentAttack(ASC, bCanCombo);
}

const FAbilityStruct* UGT_CombatComponent::GetCurrentAttack() const
{
	return CurrentAttack.GetRow<FAbilityStruct>(TEXT("GetCurrentAttack"));
}

void UGT_CombatComponent::TryActivateCurrentAttack(UAbilitySystemComponent* ASC, bool bCancelActive)
{
	const FAbilityStruct* Attack = GetCurrentAttack();
	if (!Attack || !Attack->AbilityInfo.BaseAbility)
	{
		UE_LOG(LogTG, Warning, TEXT("ActivateAttack: row '%s' is missing or has no ability"), *CurrentAttack.RowName.ToString());
		return;
	}

	const TSubclassOf<UGameplayAbility> AbilityClass = Attack->AbilityInfo.BaseAbility;
	if (bCancelActive)
	{
		const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(AbilityClass);
		if (Spec && Spec->IsActive())
		{
			ASC->CancelAbility(Spec->Ability);
		}
	}
	ASC->TryActivateAbilityByClass(AbilityClass);
}

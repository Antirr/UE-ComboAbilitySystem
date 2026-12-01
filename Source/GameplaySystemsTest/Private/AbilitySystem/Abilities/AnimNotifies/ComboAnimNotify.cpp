// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/AnimNotifies/ComboAnimNotify.h"

#include "ISComps/GT_CombatComponent.h"

void UComboAnimNotify::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration)
{
	if (AActor* Owner = MeshComp->GetOwner())
	{
		if (UGT_CombatComponent* ComboManager = Owner->FindComponentByClass<UGT_CombatComponent>())
		{
			ComboManager->bCanCombo = true;
		}
	}
}

void UComboAnimNotify::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (AActor* Owner = MeshComp->GetOwner())
	{
		if (UGT_CombatComponent* ComboManager = Owner->FindComponentByClass<UGT_CombatComponent>())
		{
			ComboManager->bCanCombo = false;
		}
	}
}

// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/AnimNotifies/AttackAnimNotify.h"

#include "AbilitySystemComponent.h"

void UAttackAnimNotify::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration)
{
	UAbilitySystemComponent* ASC = MeshComp->GetOwner()->FindComponentByClass<UAbilitySystemComponent>();
	if (ASC && ComboTag.IsValid())
	{
		ASC->AddLooseGameplayTag(ComboTag);
	}
}

void UAttackAnimNotify::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	UAbilitySystemComponent* ASC = MeshComp->GetOwner()->FindComponentByClass<UAbilitySystemComponent>();
	if (ASC && ComboTag.IsValid())
	{
		ASC->RemoveLooseGameplayTag(ComboTag);
	}
}
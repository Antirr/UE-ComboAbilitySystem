// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AttackingData.generated.h"

UCLASS()
class GAMEPLAYSYSTEMSTEST_API UAttackingData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attacks")
	TArray<FDataTableRowHandle> LightAttacks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attacks")
	TArray<FDataTableRowHandle> HeavyAttacks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Special Moves")
	FDataTableRowHandle SneakAttack;
};

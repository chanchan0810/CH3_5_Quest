// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ChanGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class CH3_5_QUEST_API UChanGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:

	UChanGameInstance();


	UPROPERTY(VIsibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 TotalScore;

	UPROPERTY(VIsibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 CurrentLevelIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameResult")
	int32 FinalLevelIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameResult")
	int32 FinalWaveIndex = 1;

	UFUNCTION(BlueprintCallable, Category = "GameData")
	void AddToScore(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "GameData")
	void ResetGameData();

	
};

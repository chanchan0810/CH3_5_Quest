// Fill out your copyright notice in the Description page of Project Settings.


#include "ChanGameInstance.h"

UChanGameInstance::UChanGameInstance()
{
 TotalScore = 0;
 CurrentLevelIndex = 0;
}



void UChanGameInstance::AddToScore(int32 Amount)
{
	TotalScore += Amount;
	UE_LOG(LogTemp, Warning, TEXT("Total Score Updated: %d"), TotalScore);
}

void UChanGameInstance::ResetGameData()
{
	TotalScore = 0;
	CurrentLevelIndex = 0;

	UE_LOG(LogTemp, Warning,
		TEXT("Game Data Reset"));
}
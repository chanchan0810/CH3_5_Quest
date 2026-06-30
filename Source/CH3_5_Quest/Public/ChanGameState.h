// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "Wave.h"
#include "ChanGameState.generated.h"

/**
 * 
 */
UCLASS()
class CH3_5_QUEST_API AChanGameState : public AGameState
{
	GENERATED_BODY()

public:
	AChanGameState();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
	int32 Score;

	UPROPERTY(VIsibleAnywhere, BlueprintReadOnly, Category = "Coin")
	int32 SpawnedCoinCount;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
	int32 CollectedCoinCount;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	float LevelDuration;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 CurrentLevelIndex;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 MaxLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
	int32 CurrentWave;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
	TArray<FName> LevelMapNames;

	FTimerHandle LevelTimerHandle;
	FTimerHandle HUDUpdateTimerHandle;



	UFUNCTION(BlueprintPure, Category = "Score")
	int32 GetScore() const { return Score; }

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddScore(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Level")
	void OnGameOver();
	void OnGameClear();

	virtual void BeginPlay() override;


	void StartLevel();
	void OnLevelTimeUp();
	void OnCoinCollected();
	void UpdateHUD();
	void EndLevel();
	void StartWave();
	void NextWave();
	void LoadWaveData();
	void CheckWaveClear();

	

protected:

	
	UPROPERTY(EditAnywhere, Category = "Wave")
	UDataTable* WaveDataTable;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
	int32 WaveScore;
 
	UPROPERTY(EditAnywhere, Category = "Wave")
	int32 MaxWave;

	UPROPERTY(BlueprintReadOnly, Category = "Wave")
	int32 TargetScore;

	UPROPERTY(BlueprintReadOnly, Category = "Wave")
	int32 SpawnCount;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
	float CurrentWaveTime = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    bool bIsLevelEnding = false;

	UPROPERTY()
	TArray<AActor*> CurrentWaveItems;


	void ClearCurrentWaveItems();

};


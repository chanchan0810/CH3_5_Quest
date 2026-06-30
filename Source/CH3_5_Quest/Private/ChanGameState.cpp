// Fill out your copyright notice in the Description page of Project Settings.


#include "ChanGameState.h"
#include "ChanPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "SpawnVolume.h"
#include "ChanGameInstance.h"
#include "CoinItem.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"


AChanGameState::AChanGameState()
{
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	LevelDuration = 10.0f;
	CurrentLevelIndex = 0;
	MaxLevel = 3;
	TargetScore = 0;
	CurrentWave = 1;
	WaveScore = 0;
	MaxWave = 3;
	SpawnCount = 0;
}

void AChanGameState::StartLevel()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AChanPlayerController* ChanPlayerController = Cast<AChanPlayerController>(PlayerController))
		{
			ChanPlayerController->ShowGameHUD();
		}
	}

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UChanGameInstance* ChanGameInstance = Cast<UChanGameInstance>(GameInstance);
		if (ChanGameInstance)
		{
			CurrentLevelIndex = ChanGameInstance->CurrentLevelIndex;
		}
	}
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	Score = 0;
	WaveScore = 0;
	CurrentWave = 1;
	bIsLevelEnding = false;

	StartWave();
}








void AChanGameState::BeginPlay()
{
	Super::BeginPlay();

	StartLevel();
}






void AChanGameState::LoadWaveData()
{
	if (!WaveDataTable)
	{
		UE_LOG(LogTemp, Error, TEXT("WaveDataTable이 할당되지 않았습니다!"));
		return;
	}

	FString RowNameStr = FString::Printf(TEXT("Level%d_Wave%d"), CurrentLevelIndex + 1, CurrentWave);
	FName RowName = FName(*RowNameStr);

	static const FString ContextString(TEXT("WaveDataRowContext"));
	FWaveData* WaveData = WaveDataTable->FindRow<FWaveData>(RowName, ContextString);

	if (WaveData)
	{
		LevelDuration = WaveData->TimeLimit;
		TargetScore = WaveData->TargetScore;
		SpawnCount = WaveData->SpawnCount;
	}
	else
	{
		// 데이터 테이블을 못 찾았을 때의 방어 코드 (기본값 회귀)
		LevelDuration = 10.0f;
		UE_LOG(LogTemp, Error, TEXT("데이터 테이블에서 Row [%s] 를 찾을 수 없습니다!"), *RowNameStr);
	}
}


void AChanGameState::AddScore(int32 Amount)
{
	Score += Amount;
	WaveScore += Amount;

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UChanGameInstance* ChanGameInstance = Cast<UChanGameInstance>(GameInstance);
		if (ChanGameInstance)
		{
			ChanGameInstance->AddToScore(Amount);
			CheckWaveClear();
		}
	}
}





void AChanGameState::CheckWaveClear()
{
	if (WaveScore >= TargetScore)
	{
		NextWave();
	}
}







void AChanGameState::OnLevelTimeUp()
{
	if (WaveScore < TargetScore)
	{
		UE_LOG(LogTemp, Warning, TEXT("시간 초과!"));
		OnGameOver();
		return;
	}

	NextWave();
}







void AChanGameState::OnCoinCollected()
{
	CollectedCoinCount++;

	UE_LOG(LogTemp, Warning,
		TEXT("Coin : %d / %d"),
		CollectedCoinCount,
		SpawnedCoinCount);

	UE_LOG(LogTemp, Warning,
		TEXT("Wave Score : %d / %d"),
		WaveScore,
		TargetScore);
}





void AChanGameState::StartWave()
{
	ClearCurrentWaveItems();
	LoadWaveData();

	WaveScore = 0;

	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;

	TArray<AActor*> FoundVolumes;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		ASpawnVolume::StaticClass(),
		FoundVolumes);

	if (FoundVolumes.Num() > 0)
	{
		ASpawnVolume* SpawnVolume =
			Cast<ASpawnVolume>(FoundVolumes[0]);

		if (SpawnVolume)
		{
			CurrentWaveItems = SpawnVolume->SpawnItems(SpawnCount);
			SpawnedCoinCount = SpawnCount;

			TArray<AActor*> AllActors;

			UGameplayStatics::GetAllActorsWithInterface(GetWorld(), UItemInterface::StaticClass(), AllActors);
			for (AActor* Actor : AllActors)
			{
				if (Actor)
				{
					CurrentWaveItems.Add(Actor);
				}
			}
		}
	}

	GetWorldTimerManager().SetTimer(
		LevelTimerHandle,
		this,
		&AChanGameState::OnLevelTimeUp,
		LevelDuration,
		false);

	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&AChanGameState::UpdateHUD,
		0.1f,
		true);

	UpdateHUD();
}





void AChanGameState::ClearCurrentWaveItems()
{
	for (AActor* Item : CurrentWaveItems)
	{
		if (Item && Item->IsValidLowLevel())
		{
			Item->Destroy();
		}
	}
	CurrentWaveItems.Empty();
}




void AChanGameState::NextWave()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(HUDUpdateTimerHandle);

	CurrentWave++;

	if (CurrentWave > MaxWave)
	{
		EndLevel();
		return;
	}

	StartWave();
}







void AChanGameState::EndLevel()
{
	if (bIsLevelEnding)
	{
		return;
	}
	bIsLevelEnding = true;

	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(HUDUpdateTimerHandle);

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UChanGameInstance* ChanGameInstance = Cast<UChanGameInstance>(GameInstance);
		if (ChanGameInstance)
		{
			CurrentLevelIndex++;
			ChanGameInstance->CurrentLevelIndex = CurrentLevelIndex;
		}
	}
	if (CurrentLevelIndex >= MaxLevel)
	{
		OnGameClear();
		return;
	}

	if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
	{
		UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
	}
	else
	{
		OnGameClear();
	}
}







void AChanGameState::OnGameOver()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(HUDUpdateTimerHandle);

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UChanGameInstance* ChanGameInstance = Cast<UChanGameInstance>(GameInstance);
		if (ChanGameInstance)
		{
			ChanGameInstance->FinalLevelIndex = CurrentLevelIndex;
			ChanGameInstance->FinalWaveIndex = CurrentWave;
		}
	}

	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AChanPlayerController* ChanPlayerController = Cast<AChanPlayerController>(PlayerController))
		{
			ChanPlayerController->ShowMainMenu(true);
		}
	}
}







void AChanGameState::OnGameClear()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(HUDUpdateTimerHandle);

	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AChanPlayerController* ChanPlayerController = Cast<AChanPlayerController>(PlayerController))
		{
			ChanPlayerController->ShowMainMenu(true, true);
		}
	}
}







void AChanGameState::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AChanPlayerController* ChanPlayerController = Cast<AChanPlayerController>(PlayerController))
		{
			if (UUserWidget* HUDWidget = ChanPlayerController->GetHUDWidget())
			{
				if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Time"))))
				{
					float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
					RemainingTime = FMath::Max(0.0f, RemainingTime);
					TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingTime)));
				}

				if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Score"))))
				{
					ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), WaveScore)));
				}

				if (UTextBlock* LevelIndexText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Level"))))
				{
					FString LevelWaveString = FString::Printf(TEXT("Level %d - %d Wave"), CurrentLevelIndex + 1, CurrentWave);
					LevelIndexText->SetText(FText::FromString(LevelWaveString));
				}

				if (UTextBlock* WaveText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TargetScore"))))
				{
					WaveText->SetText(FText::FromString(FString::Printf(TEXT("Target: %d"), TargetScore)));
				}
			}
		}
	}
}
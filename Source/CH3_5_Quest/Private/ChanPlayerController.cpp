// Fill out your copyright notice in the Description page of Project Settings.


#include "ChanPlayerController.h"
#include "ChanGameState.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "ChanGameInstance.h"
#include "Kismet/GameplayStatics.h"


AChanPlayerController::AChanPlayerController()
	: InputMappingContext(nullptr), MoveAction(nullptr), LookAction(nullptr), 
		HUDWidgetClass(nullptr), HUDWidgetInstance(nullptr), 
		MainMenuWidgetClass(nullptr), MainMenuWidgetInstance(nullptr)
{

}

void AChanPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
	
	FString CurrentMapName = GetWorld()->GetMapName();
	if (CurrentMapName.Contains("MenuLevel"))
	{
		ShowMainMenu(false);
	}

	UE_LOG(LogTemp, Warning, TEXT("WidgetClass : %s"),
		*GetNameSafe(MainMenuWidgetClass));
}



UUserWidget* AChanPlayerController::GetHUDWidget() const
{
	return HUDWidgetInstance;
}


void AChanPlayerController::ShowMainMenu(bool bIsRestart, bool bIsClear)
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}

	if (MainMenuWidgetClass)
	{
		MainMenuWidgetInstance = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);

		if (MainMenuWidgetInstance)
		{
			MainMenuWidgetInstance->AddToViewport();
			bShowMouseCursor = true;
			SetInputMode(FInputModeUIOnly());
		}

		UTextBlock* TitleText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("GameOverText")));
		UTextBlock* FinalRecordText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("FinalRecordText")));
		UTextBlock* ButtonText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("StartButtonText")));

		if (bIsRestart)
		{
			if (ButtonText) ButtonText->SetText(FText::FromString(TEXT("Restart")));

			if (bIsClear)
			{
				if (TitleText) TitleText->SetText(FText::FromString(TEXT("Game Clear!")));
				if (FinalRecordText) FinalRecordText->SetText(FText::FromString(TEXT("Congraturation!")));
			}
			else
			{
				if (TitleText) TitleText->SetText(FText::FromString(TEXT("Game Over!")));

				if (FinalRecordText)
				{
					if (AGameStateBase* GameStateBase = GetWorld()->GetGameState())
					{
						if (AChanGameState* ChanGameState = Cast<AChanGameState>(GameStateBase))
						{
							FString RecordStr = FString::Printf(TEXT("최종기록 : %d Level - %d Wave"),
								ChanGameState->CurrentLevelIndex + 1,
								ChanGameState->CurrentWave);
							FinalRecordText->SetText(FText::FromString(RecordStr));
						}
					}
				}
			}

			UFunction* PlayAnimFunc = MainMenuWidgetInstance->FindFunction(FName("PlayGameOverAnim"));
			if (PlayAnimFunc)
			{
				MainMenuWidgetInstance->ProcessEvent(PlayAnimFunc, nullptr);
			}
		}
		else
		{
			if (ButtonText) ButtonText->SetText(FText::FromString(TEXT("Start")));
			if (AGameStateBase* GameStateBase = GetWorld()->GetGameState())
			{
				if (AChanGameState* ChanGameState = Cast<AChanGameState>(GameStateBase))
				{
					GetWorldTimerManager().ClearTimer(ChanGameState->LevelTimerHandle);
					GetWorldTimerManager().ClearTimer(ChanGameState->HUDUpdateTimerHandle);
				}
			}
		}
	}
}



void AChanPlayerController::ShowGameHUD()
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}

	if (HUDWidgetClass)
	{
		HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);

		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->AddToViewport();
			bShowMouseCursor = false;
			SetInputMode(FInputModeGameOnly());
		}

		AChanGameState* ChanGameState = GetWorld() ? GetWorld() ->
										GetGameState<AChanGameState>() : nullptr;
		if (ChanGameState)
		{
			ChanGameState->UpdateHUD();
		}
	}
}



void AChanPlayerController::StartGame()
{
	if (UChanGameInstance* ChanGameInstance = Cast<UChanGameInstance>
												(UGameplayStatics::GetGameInstance(this)))
	{
		ChanGameInstance->CurrentLevelIndex = 0;
		ChanGameInstance->TotalScore = 0;
	}
	UGameplayStatics::OpenLevel(GetWorld(), FName("Chan_Map_1"));
	UE_LOG(LogTemp, Warning, TEXT("StartGame Called"));

}
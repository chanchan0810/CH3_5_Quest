// Copyright Epic Games, Inc. All Rights Reserved.

#include "CH3_5_QuestGameMode.h"
#include "ChanCharacter.h"
#include "ChanGameState.h"
#include "UObject/ConstructorHelpers.h"

ACH3_5_QuestGameMode::ACH3_5_QuestGameMode()
{
    GameStateClass = AChanGameState::StaticClass();
}
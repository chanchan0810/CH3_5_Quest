// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinItem.h"
#include "Engine/World.h"
#include "ChanGameState.h"



ACoinItem::ACoinItem()
{
	PointValue = 0;

	ItemType = "DefaultCoin";
}



void ACoinItem::ActivateItem(AActor* Activator)
{
    if (Activator && Activator->ActorHasTag("Player"))
    {
        if (UWorld* World = GetWorld())
        {
            if (AChanGameState* GameState = World->GetGameState<AChanGameState>())
            {
                GameState->AddScore(PointValue);
				GameState->OnCoinCollected();
                GameState->CheckWaveClear();
            }
        }
        DestroyItem();
    }
}
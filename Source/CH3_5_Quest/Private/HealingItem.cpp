// Fill out your copyright notice in the Description page of Project Settings.

#include "HealingItem.h"
#include "ChanCharacter.h"


AHealingItem::AHealingItem()
{
	HealAmount = 20.0f;

	ItemType = "Healing";
}



void AHealingItem::ActivateItem(AActor* Activator)
{
	if (Activator && Activator->ActorHasTag("Player"))
	{
		if (AChanCharacter* PlayerCharacter = Cast<AChanCharacter>(Activator))

		{

			PlayerCharacter->AddHealth(HealAmount);

		}
		
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green,
					FString::Printf(TEXT("Get Health!"), HealAmount));

		DestroyItem();
	}
}
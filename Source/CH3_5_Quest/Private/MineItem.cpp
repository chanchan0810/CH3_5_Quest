// Fill out your copyright notice in the Description page of Project Settings.


#include "MineItem.h"
#include "Kismet/GamePlayStatics.h"
#include "Components/SphereComponent.h"


AMineItem::AMineItem()
{

	ExplosionDelay = 5.0f;
	ExplosionRadius = 300.0f;
	ExplosionDamage = 35.0f;

	ItemType = "Mine";

	ExplosionCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ExplosionCollision"));
	ExplosionCollision->InitSphereRadius(ExplosionRadius);
	ExplosionCollision->SetCollisionProfileName(TEXT("OverlapDynamic"));
	ExplosionCollision->SetupAttachment(Scene);
}



void AMineItem::ActivateItem(AActor* AActivator)
{
	GEngine->AddOnScreenDebugMessage(
		-1,
		5.f,
		FColor::Red,
		TEXT("ActivateItem Called")
	);

	GetWorld()->GetTimerManager().SetTimer(ExplosionTimerHandle, this,
									&AMineItem::Explode, ExplosionDelay, false);
}


void AMineItem::Explode()
{
	TArray<AActor*> OverlappingActors;

	ExplosionCollision->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{  
		if (Actor && Actor->ActorHasTag("Player"))
		{  
			UGameplayStatics::ApplyDamage(Actor, ExplosionDamage, nullptr, this, UDamageType::StaticClass());
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green,
											FString::Printf(TEXT("Player damaged!"), ExplosionDamage));
		}
	}
	DestroyItem();
}
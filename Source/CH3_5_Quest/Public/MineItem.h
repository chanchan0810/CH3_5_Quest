// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"

#include "MineItem.generated.h"

/**
 * 
 */
UCLASS()
class CH3_5_QUEST_API AMineItem : public ABaseItem
{
	GENERATED_BODY()


public:

	AMineItem();



	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ExplosionDelay;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ExplosionRadius;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ExplosionDamage;

	USphereComponent* ExplosionCollision;
	FTimerHandle ExplosionTimerHandle;


	virtual void ActivateItem(AActor* AActivator) override;
	void Explode();
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SI_SaveGame.generated.h"

/**
 * 
 */
UCLASS()
class SPACEINVADERS_API USI_SaveGame : public USaveGame
{
	GENERATED_BODY()

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
	int32 HighScore = 0;
	
};

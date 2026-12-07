// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SI_GameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHighScoreChanged, int64, NewHighScore);

/**
 *
 */
UCLASS()
class SPACEINVADERS_API USI_GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	UFUNCTION(BlueprintPure, Category = "Score")
	int64 GetHighScore() const { return HighScore; }

	// Llamar al terminar la partida
	UFUNCTION(BlueprintCallable, Category = "Score")
	void SubmitScore(int64 NewScore);

private:
	int64 HighScore = 0;

	static const FString SaveSlotName;
};

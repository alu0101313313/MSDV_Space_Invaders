// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SI_GameModeBase.generated.h"

DECLARE_DELEGATE(FStandardDelegateSignature)
DECLARE_MULTICAST_DELEGATE_OneParam(FOneParamMulticastDelegateSignature, int32);
DECLARE_DELEGATE_OneParam(FOneParamDelegateSignature, int32)

/**
 *
 */
UCLASS()
class SPACEINVADERS_API ASI_GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASI_GameModeBase();

	//------------------------------------------------
	// Spawned squad
	//------------------------------------------------
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level Layout")
	TSubclassOf<class ASI_InvaderSquad> InvaderSquadClass;

	//------------------------------------------------
	// Point where the squad is spawned at
	//---------------------------------------------
	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Level Layout")
	FVector spawnLocation;

	// Delegates
	FStandardDelegateSignature SquadOnLeftSide;           // Invader -> Squad 
	FStandardDelegateSignature SquadOnRightSide;          // Invader -> Squad
	FStandardDelegateSignature SquadFinishesDown;         // Invader -> Squad
	FStandardDelegateSignature SquadSuccessful;           // Invader -> GameMode
	FOneParamMulticastDelegateSignature InvaderDestroyed; // Invader -> Squad Invader -> Player

	FOneParamMulticastDelegateSignature NewSquad;         // Squad -> Game Mode
	FStandardDelegateSignature PlayerZeroLifes;           // Player -> Game Mode

	UFUNCTION(BlueprintCallable)
	void RegenerateSquad();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty")
	int64 CurrentLevel;

	UFUNCTION(BlueprintCallable, Category = "Dificulty")
	float GetSpeedMultiplier() const;

	UFUNCTION(BlueprintCallable, Category = "Dificulty")
	float GetFireRateMultiplier() const;

protected:
	virtual void BeginPlay() override;

	// Delegate bindings
	UFUNCTION(BlueprintCallable)
	void OnNewSquad(int32 lifes);

	void EndGame();

	UFUNCTION(BlueprintCallable)
	void OnPlayerZeroLifes();

	// Increase Difficulty
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
	float speedIncreasePerLevel = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
	float fireRateIncreasePerLevel = 0.3f;

	// Max multipliers
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
	float maxSpeedMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
	float maxFireRateMultiplier = 5.0f;

private:
	UPROPERTY(VisibleAnywhere)
	ASI_InvaderSquad *spawnedInvaderSquad;
};

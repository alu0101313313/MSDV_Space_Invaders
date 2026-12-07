// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SI_InvaderSquad.generated.h"

enum class EInvaderMovementType : uint8;

class SI_Invader;

UCLASS()
class SPACEINVADERS_API ASI_InvaderSquad : public AActor
{
	GENERATED_BODY()

public:

	UPROPERTY()
	class USceneComponent* Root;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Squad movement")
	EInvaderMovementType state;

	UPROPERTY(VisibleAnyWhere, BlueprintReadWrite, Category = "Squad movement")
	EInvaderMovementType previousState;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Squad movement")
	float freeJumpRate;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Squad movement")
	float horizontalVelocity;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Squad movement")
	float verticalVelocity;

	// Increase Difficulties
	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Squad movement")
	float baseHorizontalVelocity;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Squad movement")
	float baseVerticalVelocity;

	ASI_InvaderSquad();

	UFUNCTION(BlueprintCallable)
	void UpdateSquadState(float delta);

public:

	// Called every frame
	virtual void Tick(float DeltaTime) override;


protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Squad Spawner")
	TSubclassOf<class ASI_Invader> invaderClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Squad Spawner")
	int32 nRows;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Squad Spawner")
	int32 nCols;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Squad Spawner")
	float extraSeparation;
		

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<class ASI_Invader*> SquadMembers;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void Destroyed() override;

private:

	int32 numberOfMembers;

	UPROPERTY()
	class ASI_Invader* invaderTemplate;

	float timeFromLastFreeJump;

	void SquadOnLeftSide();
	void SquadOnRightSide();
	void SquadFinishesDown();
	void RemoveInvader(int32 ind);

	UPROPERTY()
	class ASI_GameModeBase* MyGameMode;

	// Values for initializing defaults
	static const int32 defaultNRows = 1;
	static const int32 defaultNCols = 1;
	static  constexpr const float defaultHorizontalVelocity = 1000.0f;
	static  constexpr const float defaultVerticalVelocity = 1000.0f;
	static  constexpr const float defaultExtraSeparation = 0.0f;

};

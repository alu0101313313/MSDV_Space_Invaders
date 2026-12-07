// Fill out your copyright notice in the Description page of Project Settings.

#include "SI_GameModeBase.h"
#include "SI_Pawn.h"
#include "SI_PlayerController.h"
#include "SI_InvaderSquad.h"

#include "Kismet/GameplayStatics.h"

ASI_GameModeBase::ASI_GameModeBase()
	: spawnLocation{}
	, spawnedInvaderSquad{}
	, CurrentLevel{ 0 }
{
	DefaultPawnClass = ASI_Pawn::StaticClass();
	PlayerControllerClass = ASI_PlayerController::StaticClass();
	InvaderSquadClass = ASI_InvaderSquad::StaticClass();
}

void ASI_GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	// Delegate bindings:
	this->NewSquad.AddUObject(this, &ASI_GameModeBase::OnNewSquad);

	this->PlayerZeroLifes.BindUObject(this, &ASI_GameModeBase::OnPlayerZeroLifes);

	RegenerateSquad();
}

void ASI_GameModeBase::RegenerateSquad()
{
	if (this->spawnedInvaderSquad != nullptr)
		this->spawnedInvaderSquad->Destroy();
	if (InvaderSquadClass)
	{
		ASI_InvaderSquad* squad = Cast<ASI_InvaderSquad>(InvaderSquadClass->GetDefaultObject());
		this->spawnedInvaderSquad = Cast<ASI_InvaderSquad>(GetWorld()->SpawnActor(InvaderSquadClass, &spawnLocation));
	}
}

void ASI_GameModeBase::OnNewSquad(int32 lifes) {
	// GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, FString::Printf(TEXT("Nueva escuadra")));
	++CurrentLevel;
	RegenerateSquad();
}

void ASI_GameModeBase::EndGame()
{
	if(this->spawnedInvaderSquad != nullptr)
	{
		this->spawnedInvaderSquad->Destroy();
	}

	UGameplayStatics::OpenLevel(this, FName("Menu"));
}

void ASI_GameModeBase::OnPlayerZeroLifes()
{
	EndGame();
}

float ASI_GameModeBase::GetSpeedMultiplier() const
{
	const float speedMultiplier = 1.0f + CurrentLevel * speedIncreasePerLevel;
	return FMath::Min(speedMultiplier, maxSpeedMultiplier);
}

float ASI_GameModeBase::GetFireRateMultiplier() const
{
	const float fireRateMultiplier = 1.0f + CurrentLevel * fireRateIncreasePerLevel;
	return FMath::Min(fireRateMultiplier, maxFireRateMultiplier);
}
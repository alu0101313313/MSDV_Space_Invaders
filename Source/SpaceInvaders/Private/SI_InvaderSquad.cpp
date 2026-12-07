// Fill out your copyright notice in the Description page of Project Settings.

#include "SI_InvaderSquad.h"
#include "SI_Invader.h"
#include "SI_InvaderMovementComponent.h"
#include "SI_GameModeBase.h"

#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundCue.h"

ASI_InvaderSquad::ASI_InvaderSquad()
	: state{EInvaderMovementType::STOP}, previousState{EInvaderMovementType::STOP}, freeJumpRate{0.0001f}, horizontalVelocity{300.0f}, verticalVelocity{300.0f}, nRows{ASI_InvaderSquad::defaultNRows}, nCols{ASI_InvaderSquad::defaultNCols}, extraSeparation(ASI_InvaderSquad::defaultExtraSeparation), numberOfMembers{nRows * nCols}
{
	PrimaryActorTick.bCanEverTick = true;

	// Create Components in actor
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	RootComponent = Root; // We need a RootComponent to have a base transform
}

void ASI_InvaderSquad::BeginPlay()
{
	Super::BeginPlay();

	UWorld *TheWorld = GetWorld();

	// Bind to delegates
	if (TheWorld != nullptr)
	{
		AGameModeBase *GameMode = UGameplayStatics::GetGameMode(TheWorld);
		MyGameMode = Cast<ASI_GameModeBase>(GameMode);
		if (MyGameMode != nullptr)
		{
			MyGameMode->SquadOnRightSide.BindUObject(this, &ASI_InvaderSquad::SquadOnRightSide);
			MyGameMode->SquadOnLeftSide.BindUObject(this, &ASI_InvaderSquad::SquadOnLeftSide);
			MyGameMode->SquadFinishesDown.BindUObject(this, &ASI_InvaderSquad::SquadFinishesDown);
			MyGameMode->InvaderDestroyed.AddUObject(this, &ASI_InvaderSquad::RemoveInvader);
		
			const float speedMultiplier = MyGameMode->GetSpeedMultiplier();
			horizontalVelocity *= speedMultiplier;
			verticalVelocity *= speedMultiplier;

		}
	}

	// Set Invader Template with Default Value for invaderClass
	if (invaderClass->IsChildOf<ASI_Invader>())
		invaderTemplate = NewObject<ASI_Invader>(this, invaderClass->GetFName(), RF_NoFlags, invaderClass.GetDefaultObject());
	else
		invaderTemplate = NewObject<ASI_Invader>();

	// Spawn Invaders
	FVector actorLocation = GetActorLocation();
	FVector spawnLocation = actorLocation;
	FRotator spawnRotation = FRotator(0.0f, 180.0f, 0.0f); // Invader Forward is oposite to Player Forward (Yaw rotation)
	FActorSpawnParameters spawnParameters;
	int32 count = 0;
	ASI_Invader *spawnedInvader;
	float radiusX = 0.0f;
	float radiusY = 0.0f;
	for (int i = 0; i < this->nCols; i++)
	{
		for (int j = 0; j < this->nRows; j++)
		{
			// invaderTemplate->SetPositionInSquad(count);

			spawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			spawnParameters.Template = invaderTemplate;
			spawnedInvader = GetWorld()->SpawnActor<ASI_Invader>(spawnLocation, spawnRotation, spawnParameters);
			spawnedInvader->SetPositionInSquad(count);
			++count;
			SquadMembers.Add(spawnedInvader);
			float r = spawnedInvader->GetBoundRadius();
			if (r > radiusX)
				radiusX = r;
			if (r > radiusY)
				radiusY = r;
			spawnLocation.X += radiusX * 2 + this->extraSeparation;
		}
		spawnLocation.X = actorLocation.X;
		spawnLocation.Y += radiusY * 2 + this->extraSeparation;
	}

	this->numberOfMembers = count;

	this->state = EInvaderMovementType::RIGHT;
}

void ASI_InvaderSquad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateSquadState(DeltaTime);
}

void ASI_InvaderSquad::Destroyed()
{
	for (ASI_Invader *invader : SquadMembers)
	{
		if (invader != nullptr)
			invader->Destroy();
	}
	Super::Destroyed();
}

void ASI_InvaderSquad::UpdateSquadState(float delta)
{

	TArray<ASI_Invader *> survivors;

	for (auto invader : SquadMembers)
	{
		//------------------------------------
		if (invader)
		{ // very important, first nullptr is checked!.

			// First, we get de movement component
			USI_InvaderMovementComponent *imc = (USI_InvaderMovementComponent *)invader->GetComponentByClass(USI_InvaderMovementComponent::StaticClass());

			// Now, its state is updated
			if (imc)
			{
				if (imc->state != EInvaderMovementType::FREEJUMP)
				{
					survivors.Emplace(invader);
					imc->horizontalVelocity = horizontalVelocity;
					imc->verticalVelocity = verticalVelocity;
					imc->state = state;
				}
			}
		}

		//------------------------------------
	}
	this->timeFromLastFreeJump += delta;
	float val = FMath::RandRange(0.0f, 1.0f);
	int32 countSurvivors = survivors.Num();
	if (countSurvivors > 0 && val < (1.0 - FMath::Exp(-freeJumpRate * this->timeFromLastFreeJump)))
	{
		int32 ind = FMath::RandRange(0, countSurvivors - 1); // Randomly select one of the living invaders
		USI_InvaderMovementComponent *imc = (USI_InvaderMovementComponent *)survivors[ind]->GetComponentByClass(USI_InvaderMovementComponent::StaticClass());
		if (imc)
		{
			// GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Blue, FString::Printf(TEXT("%s on FreeJump"), *(imc->GetName())));
			survivors[ind]->fireRate *= 100;
			imc->state = EInvaderMovementType::FREEJUMP;
		}
	}
}

// La escuadra llega al lado derecho

void ASI_InvaderSquad::SquadOnRightSide()
{
	previousState = EInvaderMovementType::LEFT;
	state = EInvaderMovementType::DOWN;
}

// La escuadra llega al lado izquierdo

void ASI_InvaderSquad::SquadOnLeftSide()
{
	previousState = EInvaderMovementType::RIGHT;
	state = EInvaderMovementType::DOWN;
}

// Cada vez que un invasor completa el movimiento de descenso

void ASI_InvaderSquad::SquadFinishesDown()
{
	static int32 countActions = 0;
	++countActions;
	if (countActions >= numberOfMembers)
	{

		countActions = 0;
		switch (previousState)
		{
		case EInvaderMovementType::RIGHT:
			state = EInvaderMovementType::LEFT;
			break;
		case EInvaderMovementType::LEFT:
			state = EInvaderMovementType::RIGHT;
			break;
		default:
			state = EInvaderMovementType::STOP;
		}
	}
}

void ASI_InvaderSquad::RemoveInvader(int32 ind)
{
	SquadMembers[ind] = nullptr;
	--this->numberOfMembers;
	if (this->numberOfMembers == 0)
	{
		// GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, FString::Printf(TEXT("All invaders out")));
		if (MyGameMode != nullptr)
		{
			// GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Green, FString::Printf(TEXT("Executing delegate")));
			MyGameMode->NewSquad.Broadcast(1); // parameter larger than 0 to avoid finishing game!
		}
	}
}
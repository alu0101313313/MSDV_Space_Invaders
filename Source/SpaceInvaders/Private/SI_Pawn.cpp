// Fill out your copyright notice in the Description page of Project Settings.

#include "SI_Pawn.h"
#include "SI_Bullet.h"
#include "SI_GameModeBase.h"
#include "SI_GameInstance.h"

#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Sound/SoundCue.h"

// Sets default values
ASI_Pawn::ASI_Pawn()
		: bFrozen(false)
		, bPaused(false)
		, pointsPerInvader{100}
		, pointsPerSquad{300}
		, velocity{1000}
		, bulletVelocity{3000}
		, AudioShootSound{}  // nullptr
		, AudioExplosion{}    // nullptr
		, MyGameMode{}        // nullptr
		, playerPoints{0}
		, playerLifes{3}
{
	PrimaryActorTick.bCanEverTick = true;

	// SetStaticMesh();

	// Audio Component
	AudioComponent = CreateDefaultSubobject<UAudioComponent>("Audio");
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
}

void ASI_Pawn::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController *PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem *Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}

	if (bulletClass->IsChildOf<ASI_Bullet>())
	{
		bulletTemplate = NewObject<ASI_Bullet>(this, bulletClass);
	}
	else
	{
		bulletTemplate = NewObject<ASI_Bullet>(this);
	}

	bulletTemplate->bulletType = BulletType::PLAYER;

	UWorld *TheWorld = GetWorld();
	if (TheWorld != nullptr)
	{
		AGameModeBase *GameMode = UGameplayStatics::GetGameMode(TheWorld);
		MyGameMode = Cast<ASI_GameModeBase>(GameMode);
		if (MyGameMode)
		{
			MyGameMode->InvaderDestroyed.AddUObject(this, &ASI_Pawn::InvaderDestroyed);
			MyGameMode->SquadSuccessful.BindUObject(this, &ASI_Pawn::SquadSuccessful);
			MyGameMode->NewSquad.AddUObject(this, &ASI_Pawn::SquadDissolved);
		}
	}
}

int64 ASI_Pawn::getPoints()
{
	return this->playerPoints;
}

int32 ASI_Pawn::getLifes()
{
	return this->playerLifes;
}

void ASI_Pawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ASI_Pawn::SetupPlayerInputComponent(UInputComponent *PlayerInputComponent)
{
	// Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent *EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &ASI_Pawn::DefenderMoveRight);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &ASI_Pawn::DefenderFire);
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &ASI_Pawn::PauseGame);
	}
}

void ASI_Pawn::DefenderMoveRight(const FInputActionValue &Value)
{
	// const float MoveValue = Value.Get<float>();
	// if (MoveValue != 0.f)
	// {
	// 	AddMovementInput(FVector::RightVector, MoveValue);

	// 	UE_LOG(LogTemp, Warning, TEXT("Move Right Input: %f"), MoveValue);
	// }

	if (bFrozen)
	{
		UE_LOG(LogTemp, Warning, TEXT("Pawn is frozen. Movement input ignored."));
		return;
	}

	const float MoveValue = Value.Get<float>();
	if (MoveValue == 0.f)
		return;

	float deltaTime = GetWorld()->GetDeltaSeconds();
	float delta = velocity * MoveValue * deltaTime;

	FVector direction = FVector::RightVector;

	AddMovementInput(direction, delta);

	UE_LOG(LogTemp, Warning, TEXT("Move Right Input: %f"), delta);
}

void ASI_Pawn::DefenderFire(const FInputActionValue &Value)
{
	if (bFrozen)
	{
		UE_LOG(LogTemp, Warning, TEXT("Pawn is frozen. Fire input ignored."));
		return;
	}

	FVector spawnLocation = GetActorLocation();
	FRotator spawnRotation = GetActorRotation();
	ASI_Bullet *bullet;
	bulletTemplate->velocity = bulletVelocity;
	bulletTemplate->dir = GetActorForwardVector();
	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	spawnParams.Template = bulletTemplate;
	bullet = Cast<ASI_Bullet>(GetWorld()->SpawnActor(bulletTemplate->GetClass(), &spawnLocation, &spawnRotation, spawnParams));

	if (AudioComponent != nullptr && AudioShootSound != nullptr)
	{
		AudioComponent->SetSound(AudioShootSound);
	}
	AudioComponent->Play();

	// UE_LOG(LogTemp, Warning, TEXT("Fire Input Received"));
}

void ASI_Pawn::PauseGame(const FInputActionValue &Value)
{
	// Implementation for pause action
	bFrozen = !bFrozen; // Toggle the frozen state
											// UE_LOG(LogTemp, Warning, TEXT("Pause Input Received"));
}

void ASI_Pawn::NotifyActorBeginOverlap(AActor *OtherActor)
{
	if (!bFrozen)
	{
		// Collision with an enemy
		if (OtherActor->IsA(ASI_Bullet::StaticClass()))
		{ // ASI_Bullet::StaticClass() obtengo un puntero a la UCLASS en memoria de ASI_BULLET
			ASI_Bullet *enemyBullet = Cast<ASI_Bullet>(OtherActor);
			if (enemyBullet->bulletType == BulletType::ENEMY)
			{
				OtherActor->Destroy();
				DestroyPlayer();
			}
		}
	}
}

void ASI_Pawn::DestroyPlayer()
{
	UWorld *TheWorld;
	TheWorld = GetWorld();

	if (TheWorld)
	{
		bFrozen = true;
		--this->playerLifes;

		UStaticMeshComponent *LocalMeshComponent = Cast<UStaticMeshComponent>(GetComponentByClass(UStaticMeshComponent::StaticClass()));

		if (LocalMeshComponent != nullptr)
		{
			LocalMeshComponent->SetVisibility(false);
		}

		if (AudioComponent != nullptr && AudioExplosion != nullptr)
		{
			AudioComponent->SetSound(AudioExplosion);
			AudioComponent->Play();
		}

		TheWorld->GetTimerManager().SetTimer(timerHandle, this, &ASI_Pawn::PostPlayerDestroyed, 3.0f, false);
	}
}

void ASI_Pawn::PostPlayerDestroyed()
{
	if (this->playerLifes == 0)
	{
		if (USI_GameInstance *GI = Cast<USI_GameInstance>(GetGameInstance()))
		{
			GI->SubmitScore(playerPoints);
		}

		if (MyGameMode)
		{
			MyGameMode->PlayerZeroLifes.ExecuteIfBound();
		}
	}

	UStaticMeshComponent *LocalMeshComponent = Cast<UStaticMeshComponent>(GetComponentByClass(UStaticMeshComponent::StaticClass()));

	if (LocalMeshComponent != nullptr)
	{
		LocalMeshComponent->SetVisibility(true);
	}

	bFrozen = false;
}

void ASI_Pawn::InvaderDestroyed(int32 id)
{
	this->playerPoints += this->pointsPerInvader;

	if (USI_GameInstance *GI = Cast<USI_GameInstance>(GetGameInstance()))
	{
		GI->SubmitScore(playerPoints);
	}
}

void ASI_Pawn::SquadDissolved(int32 val)
{
	this->playerPoints += this->pointsPerSquad;

	if (USI_GameInstance *GI = Cast<USI_GameInstance>(GetGameInstance()))
	{
		GI->SubmitScore(playerPoints);
	}
}

void ASI_Pawn::SquadSuccessful()
{
	DestroyPlayer();
	if (MyGameMode)
	{
		MyGameMode->NewSquad.Broadcast(this->playerLifes);
	}
}

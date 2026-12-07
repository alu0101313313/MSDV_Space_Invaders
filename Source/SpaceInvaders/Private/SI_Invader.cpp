// Fill out your copyright notice in the Description page of Project Settings.

#include "SI_Invader.h"
#include "SI_Bullet.h"
#include "SI_InvaderMovementComponent.h"
#include "SI_GameModeBase.h"

#include "Components/AudioComponent.h"
#include "Sound/SoundCue.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ASI_Invader::ASI_Invader()
: fireRate {0.0001f}
, bulletVelocity{3000.0f}
, bulletClass {ASI_Bullet::StaticClass()}
, positionInSquad{}
, timeFromLastShot{}
, leftSideTag {FName(ASI_Invader::leftSideTagString)}
, rightSideTag {FName(ASI_Invader::rightSideTagString)}
, downSideTag {FName(ASI_Invader::downSideTagString)}
, bFrozen {false}
, bPause {false}
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	
	// Create Components in actor

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("BaseMeshComponent");
	RootComponent = Mesh; // We need a RootComponent to have a base transform

	SetInvaderMesh();

	// Audio component
	AudioComponent = CreateDefaultSubobject<UAudioComponent>("Audio");
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);

	// Invader Movement Component
	Movement = CreateDefaultSubobject<USI_InvaderMovementComponent>("Movement");
	AddOwnedComponent(Movement); // Because UInvaderMovementComponent is only an Actor Component and not a Scene Component can't Attach To.
	
}

void ASI_Invader::SetInvaderMesh(UStaticMesh* newStaticMesh, const FString path, FVector scale) {
	const TCHAR* tpath;
	tpath = ASI_Invader::defaultStaticMeshName; // default route
	if (!Mesh) // No Mesh component
		return;

	if (!newStaticMesh) {
		if (!path.IsEmpty())
			tpath = *path;
		auto MeshAsset = ConstructorHelpers::FObjectFinder<UStaticMesh>(tpath);
		newStaticMesh = MeshAsset.Object;
	}
	if (newStaticMesh) {
		Mesh->SetStaticMesh(newStaticMesh);
		Mesh->SetRelativeScale3D(scale);
		FBoxSphereBounds meshBounds = Mesh->Bounds;
		boundOrigin = meshBounds.Origin;
		boundRadius = meshBounds.SphereRadius;
	}
}

void ASI_Invader::BeginPlay()
{
	Super::BeginPlay();

	// Generate a Bullet Template of the correct class
	if (bulletClass->IsChildOf<ASI_Bullet>())
		bulletTemplate = NewObject<ASI_Bullet>(this, bulletClass->GetFName(), RF_NoFlags, bulletClass.GetDefaultObject());
	else
		bulletTemplate = NewObject<ASI_Bullet>();

	bulletTemplate->bulletType = BulletType::ENEMY;

	baseFireRate = fireRate;

	if(AGameModeBase* GameMode = UGameplayStatics::GetGameMode(GetWorld()))
	{
		if(ASI_GameModeBase* MyGameMode = Cast<ASI_GameModeBase>(GameMode))
		{
			fireRate = baseFireRate * MyGameMode->GetFireRateMultiplier();
		}
	}

}

void ASI_Invader::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(bFrozen)
	{
		Movement->state = EInvaderMovementType::STOP;
		return;
	}

	this->timeFromLastShot += DeltaTime;

	float val = FMath::RandRange(0.0f, 1.0f);
	if (!bFrozen && val < (1.0 - FMath::Exp(-fireRate * this->timeFromLastShot)))
		Fire();

}

void ASI_Invader::Fire() 
{

	FVector spawnLocation = GetActorLocation();
	FRotator spawnRotation = GetActorRotation();
	ASI_Bullet* spawnedBullet;
	if (this->bulletTemplate) {
		this->bulletTemplate->velocity = bulletVelocity;
		this->bulletTemplate->dir = GetActorForwardVector();
		FActorSpawnParameters spawnParameters;
		spawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		spawnParameters.Template = this->bulletTemplate;
		spawnedBullet = (ASI_Bullet*)GetWorld()->SpawnActor<ASI_Bullet>(spawnLocation, spawnRotation, spawnParameters);

		if (AudioComponent != nullptr && AudioShoot != nullptr) {
			AudioComponent->SetSound(AudioShoot);
			AudioComponent->Play();
		}

		this->timeFromLastShot = 0.0f;
	}
}

void ASI_Invader::NotifyActorBeginOverlap(AActor* OtherActor) {
	// Debug
	// GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Blue, FString::Printf(TEXT("%s entered me"), *(OtherActor->GetName())));

	FName actorTag;
	if (bFrozen) // If it is already a zombie invader nothing happens.
		return;

	UWorld* TheWorld = GetWorld();
	if (TheWorld != nullptr) {
		USI_InvaderMovementComponent* imc = (USI_InvaderMovementComponent*)this->GetComponentByClass(USI_InvaderMovementComponent::StaticClass());
		bool bFreeJump = imc->state == EInvaderMovementType::FREEJUMP;
		AGameModeBase* GameMode = UGameplayStatics::GetGameMode(TheWorld);
		ASI_GameModeBase* MyGameMode = Cast<ASI_GameModeBase>(GameMode);
		UClass* otherActorClass = OtherActor->GetClass();

		//First, bullet cases
		if (OtherActor->IsA(ASI_Bullet::StaticClass())) {
			ASI_Bullet* bullet = Cast<ASI_Bullet>(OtherActor);
			if (bullet->bulletType == BulletType::PLAYER) {
				//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, FString::Printf(TEXT("Invader %d killed"), this->positionInSquad));

				OtherActor->Destroy();
				MyGameMode->InvaderDestroyed.Broadcast(this->positionInSquad);
				InvaderDestroyed();
				return;
			}
			else
				return; //It's an invader bullet, so it has to be ignored
		}

		// Overlap with other Invader is ignored
		if (OtherActor->IsA(ASI_Invader::StaticClass()))
			return;

		// Overlap with anything in freejump (except invaders and their own bullets) is a silent Destroy.
		if (bFreeJump) {
			MyGameMode->InvaderDestroyed.Broadcast(this->positionInSquad);
			Destroy();
			return;
		}

		// Squad collides with limits
		if (OtherActor->ActorHasTag(leftSideTag) && !bFreeJump)
			MyGameMode->SquadOnLeftSide.ExecuteIfBound();
		else if (OtherActor->ActorHasTag(rightSideTag) && !bFreeJump)
			MyGameMode->SquadOnRightSide.ExecuteIfBound();
		else if (OtherActor->ActorHasTag(downSideTag) && !bFreeJump) {
			MyGameMode->SquadSuccessful.ExecuteIfBound(); // Squad wins!

		}
	}
}

void ASI_Invader::InvaderDestroyed() 
{
	UWorld* TheWorld;
	TheWorld = GetWorld(); // To get utilities as the timer.


	if (TheWorld) {
		bFrozen = true; // Invader can'tmove or fire while being destroyed

		UStaticMeshComponent* LocalMeshComponent = Cast<UStaticMeshComponent>(GetComponentByClass(UStaticMeshComponent::StaticClass()));
		// Hide Static Mesh Component
		if (LocalMeshComponent != nullptr) {
			LocalMeshComponent->SetVisibility(false);
		}
		//Audio
		if (AudioComponent != nullptr && AudioExplosion != nullptr) {
			AudioComponent->SetSound(AudioExplosion);
			AudioComponent->Play();
		}
		// Wait:
		TheWorld->GetTimerManager().SetTimer(timerHandle, this, &ASI_Invader::PostInvaderDestroyed, 2.0f, false);
	}
}

void ASI_Invader::PostInvaderDestroyed() 
{
	Destroy();
}

void ASI_Invader::SetPositionInSquad(int32 index)
{
	this->positionInSquad = index;
}

int32 ASI_Invader::GetPositionInSquad()
{
	return int32(this->positionInSquad);
}

float ASI_Invader::GetBoundRadius() 
{
	return Mesh->Bounds.SphereRadius;
	
	//return this->boundRadius;
}




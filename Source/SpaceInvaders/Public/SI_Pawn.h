// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/DefaultPawn.h"
#include "SI_Pawn.generated.h"

UCLASS()
class SPACEINVADERS_API ASI_Pawn : public ADefaultPawn
{
	GENERATED_BODY()

public:
	ASI_Pawn();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bullet")
	TSubclassOf<class ASI_Bullet> bulletClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bullet")
	TObjectPtr<class USoundCue> AudioShootSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defender config")
	float bulletVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defender config")
	float velocity;

	//Points
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defender config")
	int32 pointsPerInvader;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defender config")
	int32 pointsPerSquad;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defender config")
	class USoundCue* AudioExplosion;

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

	UFUNCTION(BlueprintCallable)
	int64 getPoints();

	UFUNCTION(BlueprintCallable)
	int32 getLifes();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputMappingContext> InputMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> PauseAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> FireAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> MoveRightAction;

	void DefenderMoveRight(const struct FInputActionValue& Value);
	void DefenderFire(const struct FInputActionValue& Value);
	void PauseGame(const struct FInputActionValue& Value);

	UFUNCTION(BlueprintCallable)
	void DestroyPlayer();

	UFUNCTION(BlueprintCallable)
	void PostPlayerDestroyed();

private:
	
	bool bFrozen;
	bool bPaused;

	int64 playerPoints; // Points
	int32 playerLifes;  // Lifes

	FTimerHandle timerHandle;

	UPROPERTY()
	class ASI_Bullet* bulletTemplate;
	
	UPROPERTY()
	class ASI_GameModeBase* MyGameMode;

	UPROPERTY()
	class UAudioComponent* AudioComponent;

	void InvaderDestroyed(int32 id);
	void SquadDissolved(int32 val);
	void SquadSuccessful();

public:	

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};

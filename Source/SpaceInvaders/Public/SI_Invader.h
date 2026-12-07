// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SI_Invader.generated.h"


UCLASS()
class SPACEINVADERS_API ASI_Invader : public AActor
{
	GENERATED_BODY()
	
public:	
	
	// Sets default values for this actor's properties
	ASI_Invader();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float fireRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float bulletVelocity;

	//Invader Movement component
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class USI_InvaderMovementComponent* Movement;

	//Audio
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USoundCue* AudioShoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USoundCue* AudioExplosion;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USoundCue* AudioJet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<class ASI_Bullet> bulletClass;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

	UFUNCTION(BlueprintCallable)
	void SetInvaderMesh(class UStaticMesh* staticMesh = nullptr, const FString path = TEXT(""), FVector scale = FVector(0.5f, 0.5f, 0.5f));

	UFUNCTION(BlueprintCallable)
	void Fire();
	
	UFUNCTION(BlueprintCallable)
	void SetPositionInSquad(int32 index);

	UFUNCTION(BlueprintCallable)
	int32 GetPositionInSquad();
	
	UFUNCTION(BlueprintCallable)
	float GetBoundRadius();
protected:
	
	virtual void BeginPlay() override;
	
private:

	UPROPERTY()
	class ASI_Bullet* bulletTemplate;

	// Private Attributes
	UPROPERTY()
	class UAudioComponent* AudioComponent;
	
	UPROPERTY(VisibleInstanceOnly)
	int32 positionInSquad;

	UPROPERTY(VisibleInstanceOnly)
	float timeFromLastShot;

	UPROPERTY(VisibleAnywhere)
	FName leftSideTag;

	UPROPERTY(VisibleAnywhere)
	FName rightSideTag;

	UPROPERTY(VisibleAnywhere)
	FName downSideTag;

	UPROPERTY(VisibleAnywhere)
	float baseFireRate;

	bool bFrozen;
	bool bPause;

	// Timer to control waiting after destruction
	FTimerHandle timerHandle;

	UFUNCTION()
	void InvaderDestroyed();

	UFUNCTION()
	void PostInvaderDestroyed();

	UPROPERTY(VisibleInstanceOnly)
	FVector boundOrigin;

	UPROPERTY(VisibleInstanceOnly)
	float boundRadius;


	// Static literals of the class

	static constexpr const TCHAR* defaultStaticMeshName = TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'");
	static constexpr const TCHAR* leftSideTagString = TEXT("LeftLimit");
	static constexpr const TCHAR* rightSideTagString = TEXT("RightLimit");
	static constexpr const TCHAR* downSideTagString = TEXT("BottomLimit");

};

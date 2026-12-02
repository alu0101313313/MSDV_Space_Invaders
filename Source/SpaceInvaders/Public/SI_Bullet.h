// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SI_Bullet.generated.h"

UENUM(BlueprintType)
enum class BulletType : uint8
{
	PLAYER = 0 UMETA(DisplayName = "Player Type"),
	ENEMY = 1 UMETA(DisplayName = "Enemy Type")
};


UCLASS()
class SPACEINVADERS_API ASI_Bullet : public AActor
{
	GENERATED_BODY()
	
public:	
	ASI_Bullet();

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	BulletType bulletType = BulletType::PLAYER;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* BulletMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector dir;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float velocity;

protected:
	virtual void BeginPlay() override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

public:	
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void SetBulletMesh(class UStaticMesh* mesh = nullptr, FString path = TEXT(""), FVector scale = FVector(1.f, 1.f, 1.f));

private:
	
	FName autoDestroyTags[4] = {
		TEXT("TopLimit"),
		TEXT("BottomLimit"),
		TEXT("LeftLimit"),
		TEXT("RightLimit")
	};

	static constexpr const TCHAR* defaultStaticMeshPath = TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'");

};

// Fill out your copyright notice in the Description page of Project Settings.

#include "SI_Bullet.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
ASI_Bullet::ASI_Bullet(): bulletType(BulletType::PLAYER), dir(), velocity()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	BulletMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMeshComponent"));
  
	RootComponent = BulletMesh;
	SetBulletMesh();

	BulletMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
}

void ASI_Bullet::BeginPlay() 
{
	Super::BeginPlay();
}

// Called every frame
void ASI_Bullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector location = GetActorLocation();
	location += DeltaTime * velocity * dir;
	SetActorLocation(location);
}

void ASI_Bullet::SetBulletMesh(UStaticMesh* staticMesh, FString path, FVector scale)
{
	const TCHAR* tpath;
	tpath = ASI_Bullet::defaultStaticMeshPath;
	if(!BulletMesh) return;

	if(!staticMesh)
	{
		if(!path.IsEmpty())
		{
			tpath = *path;
		}
		auto meshAsset = ConstructorHelpers::FObjectFinder<UStaticMesh>(tpath);
		staticMesh = meshAsset.Object;
		
		if(staticMesh)
		{
			BulletMesh->SetStaticMesh(staticMesh);
			BulletMesh->SetWorldScale3D(scale);
		}
	}
}

void ASI_Bullet::NotifyActorBeginOverlap(AActor* OtherActor)
{
	for(FName tag : autoDestroyTags)
	{
		if(OtherActor->ActorHasTag(tag)){
			Destroy();
		}
	}
}
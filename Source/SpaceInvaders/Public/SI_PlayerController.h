// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SI_PlayerController.generated.h"

/**
 * 
 */
UCLASS()
class SPACEINVADERS_API ASI_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:

	ASI_PlayerController();

	virtual void BeginPlay() override;

private:

	UPROPERTY()
	TArray<class AActor*> m_cameras;
	
	FName m_mainCameraTag;

};

// Fill out your copyright notice in the Description page of Project Settings.

#include "SI_GameInstance.h"
#include "SI_SaveGame.h"
#include "Kismet/GameplayStatics.h"

const FString USI_GameInstance::SaveSlotName = TEXT("HighScoreSlot");

void USI_GameInstance::Init()
{
  Super::Init();

  // Cargar el récord al arrancar el juego
  if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
  {
    if (USI_SaveGame *Loaded = Cast<USI_SaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0)))
    {
      HighScore = Loaded->HighScore;
    }
  }
}

void USI_GameInstance::SubmitScore(int64 NewScore)
{
  if (NewScore <= HighScore)
  {
    return;
  }

  HighScore = NewScore;

  USI_SaveGame *SaveObj = Cast<USI_SaveGame>(UGameplayStatics::CreateSaveGameObject(USI_SaveGame::StaticClass()));
  
  if (SaveObj)
  {
    SaveObj->HighScore = HighScore;
    UGameplayStatics::SaveGameToSlot(SaveObj, SaveSlotName, 0);
  }
}
# Space Invaders Project
<sup> José Javier Ramos Carballo, [alu0101313313](https://github.com/alu0101313313)


## Table of Contents

1. [Introduction](#1-introduction)
2. [Tasks to Carry Out](#2-tasks-to-carry-out)
3. [Development](#3-development)


## 1. Introduction
In this practice for the course [Motores y Sistemas de Desarrollo para Videojuegos](https://campusvirtual.ull.es/2627/doctoradoyposgrado/course/view.php?id=2627110512) (Game Engines and Development Systems for Video Games), we are responsible for completing the deliverable on the video game Space Invaders, using the Unreal Engine 5 engine with C++.

In it, we have been responsible for building the project from scratch, using the videos provided by the professor to assemble the video game step by step. Thanks to this, this report will explain the details worth mentioning that were made compared to the videos, and will also describe in depth each of the sections added to the game itself.


## 2. Tasks to Carry Out

  1. [ ] Changes made compared to the initial project
  2. [ ] Modification 1:
  3. [ ] Modification 2:

## 3. Development

### 3.1 Changes Made Compared to the Initial Project

As mentioned in the introduction, we tried making a series of changes to adjust the project to the lessons of the course, as well as adapting elements of the game to current versions of the engine.

The most significant change made was updating to the engine's new input system, which gives us appropriate and functional movement.

To do this, we created a series of _Input Actions_ that let us adjust how the different actions in the game will work, which are reduced to:

 - Lateral movement of the playable character.
 - Firing action from the playable character.
 - Option to pause the game.

After this, to access the new system, we gathered these _Input Actions_ into a context map that the character can use to access these controls and execute these actions. This element is the _Input Mapping Context_, and it was defined as follows:

![imc](./Media/imc.png)

In this we can see each of the controls, both how they are triggered and the modifiers applied to them, such as in the case of movement with the _"A"_ button, where we apply a negation to achieve movement to the left.

With this, however, we have connected the controls but the actions are not performed correctly, since to achieve this we must indicate in the code both this connection and the different functions that each _Input Action_ produces.

```C++
if(APlayerController* PlayerController = Cast<APlayerController>(GetController()))
{
  if(UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
  {
    Subsystem->AddMappingContext(InputMappingContext, 0);
  }
}	
```
With this code we select the input subsystem the player will have, to ensure that the _Input Mapping Context_ object added to the player is the one we configured earlier.

Meanwhile, with the following code we assign each of the _Input Actions_ contained in the _Input Mapping Context_ to a function that defines how each one works.
```C++
void ASI_Pawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if(UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &ASI_Pawn::DefenderMoveRight);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &ASI_Pawn::DefenderFire);
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &ASI_Pawn::PauseGame);
	}
}
```
Finally, in the code we can see each function that enables features such as moving the character, implementing a pause menu so the game pauses, or the character itself firing lasers that take down the enemy ships.

- [x] Changes made compared to the initial project

### 3.2 Modification 1: Maximum Score System

With this modification we aimed to have a scoring system that records the maximum score in the game. To do so, we tried to ensure this value appears in every match, and that it updates in real time during play.

For this, we used two classes that derive from _USaveGame_ and _UGameInstance_.
With the first class we have the value we write to disk so that the maximum value persists across sessions, while with the second class we want this value to be maintained throughout the entire execution of the game.

Therefore, in the class deriving from _UGameInstance_, we want to load the score from disk at startup and save it to disk each time it is exceeded, or at the end of the match, so we access it at the start and at the end with the following methods:

```C++
void USI_GameInstance::Init()
{
  Super::Init();

  if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
  {
    if (USI_SaveGame *Loaded = Cast<USI_SaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0)))
    {
      HighScore = Loaded->HighScore;
    }
  }
}

```

```C++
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
```

From here, what we need to do is detect each of the calls made when adding points to the player, and when losing the match, so that the second function is called, with the goal that the new maximum score value is written at all times.

With this implementation, if the game is closed mid-match after a new maximum score has been recorded, that score will not be lost.

Then, to make this function visibly functional, we added a series of options to the project.

For the class deriving from _UGameInstance_, we must indicate in the project settings that we are using this class so that its functionality takes effect.

![GameInstance](./Media/gi_options.png)

Then, in the game's _HUD_, we duplicated the match score widget, but with the difference of adding a new _Bind_ that accesses the getter for the maximum score, allowing the value to be updated at all times.

![GetMaxScore](./Media/getMaxScore.png)

### 3.3 Modification 2: Difficulty Increase

For this modification we focused on a difficulty based on increasing both the speed of the invaders and their fire rate.

To do this, we identify levels within the game at all times, so that if we defeat the squad we advance a level, which significantly increases both the squad's speed and the firing rate of the invader ships.

We start in the _ASIGameModeBase_, where we register which level we are on, along with the multipliers we will send for speed and fire rate, allowing us to control the values by which they scale, their maximum caps, and the formulas used to scale the difficulty.

```C++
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
```

```C++
// Increase Difficulty
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
float speedIncreasePerLevel = 0.1f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
float fireRateIncreasePerLevel = 0.3f;

// Max multipliers
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
float maxSpeedMultiplier = 1.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dificulty", meta = (ClampMin = "0.0"))
float maxFireRateMultiplier = 5.0f;
```

Finally, we added an accumulator that increments whenever a squad is eliminated, so that we advance to the next level and the new speeds and fire rates are applied.

Next, we went to the _InvaderSquad_ class. The idea is that previously, with the squad's speed, _ASIGameModeBase_ was accessed on every _Tick_ to get the speed. So what was proposed to connect the multiplier functions with the squad's speed was to introduce intermediate variables that act as an immovable base value, so that as levels advance, the squad's speed scales without losing reference to the base values.

Therefore, in the _BeginPlay_ where _ASIGameModeBase_ and _InvaderSquad_ are connected is where we perform that calculation:

```C++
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

```

Meanwhile, in the _Invader_ class we modify the fire rate value under the same premise, so in the _BeginPlay_ we find the following:

```C++
baseFireRate = fireRate;

if(AGameModeBase* GameMode = UGameplayStatics::GetGameMode(GetWorld()))
{
  if(ASI_GameModeBase* MyGameMode = Cast<ASI_GameModeBase>(GameMode))
  {
    fireRate = baseFireRate * MyGameMode->GetFireRateMultiplier();
  }
}
```

- [x] Modification 2: Difficulty Increase
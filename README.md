# Proyecto Space Invaders 
<sup> José Javier Ramos Carballo, [alu0101313313](https://github.com/alu0101313313)


## Índice

1. [Introducción](#1-introducción)
2. [Tareas a Realizar](#2-tareas-a-realizar)
3. [Desarrollo](#3-desarrollo)
4. [Conclusiones](#4-conclusiones)
5. [Bibliografía](#5-bibliografía)


## 1. Introducción
En esta práctica de la asignatura [Motores y Sistemas de Desarrollo para Videojuegos](https://campusvirtual.ull.es/2627/doctoradoyposgrado/course/view.php?id=2627110512), nos encargaremos de realizar el entregable sobre el videojuego Space Invaders, en el motor Unreal Engine 5 con el lenguaje C++. 

En él, nos hemos encargado de realizar el proyecto desde cero, y utilizando los videos aportados por el profesor para realizar paso por paso el montaje del videojuego. Gracias a ello, en este informe se explicará los detalles a comentar que se han realizado respecto a los videos, y ademas se detallara en profundidad cada uno de los apartados adiccionales al propio juego.


## 2. Tareas a Realizar

  1. [ ] Cambios realizados respecto al proyecto inicial
  2. [ ] Modificación realizada 1:
  3. [ ] Modificación realizada 2:

## 3. Desarrollo

### 3.1 Cambios realizados respecto al proyecto inicial.

Como se ha comentado en la introducción, se ha probado con hacer una serie de cambios para poder ajustar el proyecto a enseñanzas de la asignatura, ademas de adaptar elementos del juego a versiones del motor actuales.

El cambio más significativo que se ha utilizado es la actualización al nuevo sistema de entrada que ofrece el motor, de forma que obtenemos un movimiento adecuado y funcional.

Para ello, creamos una serie de _Input Actions_ que nos permite ajustar como funcionarán las diferentes acciones que realizaremos en el juego que se reducen a:

 - Movimiento Lateral del personaje jugable.
 - Acción de disparar desde el personaje jugable.
 - Opcion de valor de pausa del juego.

Luego de esto, para acceder al nuevo sistema, nos encargamos de recoger estos _Input Actions_ en una mapa de contexto que tenga el personaje pueda acceder a estos controles y ejecutar estas acciones. Dicho elemento es el _Input Mapping Context_ y se definió de la siguiente manera:

![imc](./Media/imc.png)

En este podemos apreciar cada uno de los controles, tanto como se accionan como en modificadores aplicados a estos, como por ejemplo en el caso del movimiento con el boton _"A"_ que aplicamos un negado para conseguir un movimiento a la izquierda.

Con esto sin embargo, hemos conectado los controles pero las acciones no se realizan correctamente, ya que para conseguir esto debemos indicar en el codigo tanto esta conexión como las diferentes funciones que se consiguen con cada _Input Action_.

```C++
if(APlayerController* PlayerController = Cast<APlayerController>(GetController()))
{
  if(UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
  {
    Subsystem->AddMappingContext(InputMappingContext, 0);
  }
}	
```
Con este código nos encargamos de escoger el subsistema de entrada que va a tener el jugador, para garantizar que el objeto de tipo _Input Mapping Context_ que se le añada al jugador sea el que configuramos antes.

Mientras que con el siguiente código lo que tratamos es asignamos cada uno de los _Input Actions_ que trae el _Input Mapping Context_ a una función que dicta como funciona cada una. 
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
Finalmente en el código, podemos ver cada función en la que permitimos como por ejemplo, hacemos el movimiento del personaje, como implementamos un menú de pausa para que se pause el juego, o que el propio personaje dispare laseres que derriben las naves enemigas.

- [x] Cambios realizados respecto al proyecto inicial

### 3.2 Modificación realizada 1: Sistema de Puntuación Máxima

Con esta modificación buscabamos tener un sistema de puntuación que registrase la puntuación máxima en el juego. Para ello, tratamos de contemplar que este valor aparezca en cada partida, y que este se actualice en tiempo real cuando se ejecute.

Para ello utilizamos dos clases que derivan de _USaveGame_ y _UGameInstance_.
Con la primera clase tendriamos el valor que escribimos en disco para que se mantenga en cada partida con el valor máximo, mientras que con la segunda clase lo que queremos es permitir que este valor se mantenga en toda la ejecucción del juego.

Por ello, en la clase que deriva de _UGameInstance_, queremos cargar la puntuación en disco al inicio y cada vez que se supere, o al final del partida guardaremos en disco por ello accedemos a este al inicio y al final con los siguientes metodos:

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

A partir de aquí, lo que tenemos que hacer es detectar cada una de las llamadas que da al sumar puntos al jugador, y al perder la partida para que se llame a la segunda función, con la intención de que en todo momento se escriba el nuevo valor de puntuación máxima.

Con esta implementación permitimos que si se cierra el juego en medio de la partida y aun se haya registrado una nueva puntuación máxima, esta no se pierda.

Luego para poder hacer funcional de forma visible esta función lo que nos encargamos es de añadir una serie de opciones en el proyecto.

Por parte de la clase que deriva del _UGameInstante_, debemos indicar en las opciones del proyecto que estamos utilzando uesta clase para que haga efecto su función.

![GameInstance](./Media/gi_options.png)

Luego en el _HUD_ del juego lo que nos encargamos es de duplicar el de la puntuación de la partida, pero con la diferencia de añadir un nuevo _Bind_ en la que trataremos de acceder al getter de la puntuación máxima permitiendo que se consiga actualizar en todo momento el valor.

![GetMaxScore](./Media/getMaxScore.png)

### 3.3 Modificación realizada 2: Incremento Dificultad



## 4. Conclusiones
Gracias a esta práctica, podemos tener unas nociones esenciales de como 

## 5. Bibliografía
1. **Enunciado de la práctica:** [https://campusvirtual.ull.es/2627/doctoradoyposgrado/mod/assign/view.php?id=23525]()

2. **Guión de la práctica:** [https://docs.google.com/document/d/18_EWkMjJ2FBR3tfW_vu2qM16d7farPdCy09AC_LEeog/edit?tab=t.0]()
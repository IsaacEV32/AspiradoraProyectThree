// Fill out your copyright notice in the Description page of Project Settings.


#include "StatesOfGame.h"
#include "AspiradoraGamePlayerController.h"
#include "Kismet/GameplayStatics.h"
AStatesOfGame::AStatesOfGame()
{
	OnChangeState.AddUniqueDynamic(this, &AStatesOfGame::ChangeState);
	isPaused = false;
}
void AStatesOfGame::ChangeState(EStatesOfGame newState)
{
	currentState = newState;
	CheckState();

}

void AStatesOfGame::CheckState()
{
	switch (currentState)
	{
		case EStatesOfGame::InitialState:
		{
			UE_LOG(LogTemp, Warning, TEXT("Current state %d"), currentState);
			//This will be the state of the main menu
			break;
		}
		case EStatesOfGame::Running:
		{
			UE_LOG(LogTemp, Warning, TEXT("Current state %d"), currentState);
			//Add the initialization of the player 
			AAspiradoraGamePlayerController* playerController = Cast<AAspiradoraGamePlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
			playerController->SetInputMode(FInputModeGameOnly());
			playerController->SetShowMouseCursor(false);
			isPaused = false;
			playerController->SetVisiblePauseMenu(isPaused);
			UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
			break;
		}
		case EStatesOfGame::Pause:
		{
			UE_LOG(LogTemp, Warning, TEXT("Current state %d"), currentState);
			AAspiradoraGamePlayerController* playerController = Cast<AAspiradoraGamePlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
			if (!IsValid(playerController))
			{
				UE_LOG(LogTemp, Error, TEXT("Player controller not founded"));
				return;
			}
			playerController->SetInputMode(FInputModeUIOnly());
			playerController->SetShowMouseCursor(true);
			isPaused = true;
			playerController->SetVisiblePauseMenu(isPaused);
			UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.0001f);
			//Add functions when you pause the game
			break;
		}
		case EStatesOfGame::Dead:
		{
			UE_LOG(LogTemp, Warning, TEXT("Current state %d"), currentState);
			//Respawn the player 
			break;
		}
	}
}

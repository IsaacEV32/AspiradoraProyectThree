// Fill out your copyright notice in the Description page of Project Settings.


#include "StatesOfGame.h"
AStatesOfGame::AStatesOfGame()
{
	OnChangeState.AddUniqueDynamic(this, &AStatesOfGame::ChangeState);
	OnChangeState.Broadcast(EStatesOfGame::InitialState);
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
			//Add the initialization of the player 
			break;
		}
		case EStatesOfGame::Pause:
		{
			//Add functions when you pause the game
			break;
		}
		case EStatesOfGame::Dead:
		{
			//Respawn the player 
			break;
		}
	}
}

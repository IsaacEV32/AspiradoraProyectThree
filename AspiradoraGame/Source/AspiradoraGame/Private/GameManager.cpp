// Fill out your copyright notice in the Description page of Project Settings.


#include "GameManager.h"
UGameManager::UGameManager()
{
	life = 3;
	maxLife = 3;

}
void UGameManager::Init()
{
	changeGameStateManager = Cast<AStatesOfGame>(UGameplayStatics::GetGameState(this));
	UE_LOG(LogTemp, Warning, TEXT("ChangeManager: %d"), changeGameStateManager);
}
FText UGameManager::RequestChangeOfHealth()
{
	if (!IsValid(hud))
	{
		FText textNull = FText::FromString("Cargando");
		hud = UGameplayStatics::GetPlayerController(this, 0)->GetHUD<AHUDView>();
		return textNull;
	}
	if (!IsValid(changeGameStateManager))
	{
		changeGameStateManager = Cast<AStatesOfGame>(UGameplayStatics::GetGameState(this));
	}
	return hud->GetHealthIntText(life);

}

void UGameManager::OnLifeChanged(int newLife, int _maxLife)
{
	UE_LOG(LogTemp, Warning, TEXT("OnChangeHealth: life = %d, maxLife = %d"), life, maxLife);
	life = newLife;
	maxLife = _maxLife;
}

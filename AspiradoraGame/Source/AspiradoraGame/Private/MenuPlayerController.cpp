// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuPlayerController.h"
#include "Menus/MainMenu.h"
void AMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetInputMode(FInputModeUIOnly());
	SetShowMouseCursor(true);

	MainMenu = CreateWidget<UMainMenu>(GetWorld(), MainMenuClass);
	checkf(MainMenu, TEXT("Failed to create MainMenu!"));

	MainMenu->AddToViewport();
}

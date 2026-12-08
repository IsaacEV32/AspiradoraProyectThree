// Fill out your copyright notice in the Description page of Project Settings.


#include "Menus/MainMenu.h"
#include "MenuPlayerController.h"
void AMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetInputMode(FInputModeUIOnly());
	SetShowMouseCursor(true);

	MainMenu = CreateWidget<UMainMenu>(GetWorld(), MainMenuClass);
	checkf(MainMenu, TEXT("Failed to create MainMenu!"));

	MainMenu->AddToViewport();
}

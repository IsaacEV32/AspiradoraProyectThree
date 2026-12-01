// Fill out your copyright notice in the Description page of Project Settings.


#include "Menus/PauseMenu.h"
#include "Menus/MainMenuSlot.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/WidgetLayoutLibrary.h"

void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();
	if (!ResumeGameSlot)
	{
		UE_LOG(LogTemp, Error, TEXT("NewGameSlot is NULL!"));
		return;
	}
	ResumeGameSlot->OnFocused.AddUObject(this, &UPauseMenu::OnSlotFocused);
	ResumeGameSlot->OnPressed.AddUObject(this, &UPauseMenu::OnSlotPressed);
	ResumeGameSlot->SetFocus();

	MainMenuSlot->OnFocused.AddUObject(this, &UPauseMenu::OnSlotFocused);
	MainMenuSlot->OnPressed.AddUObject(this, &UPauseMenu::OnSlotPressed);

	ExitGameSlot->OnFocused.AddUObject(this, &UPauseMenu::OnSlotFocused);
	ExitGameSlot->OnPressed.AddUObject(this, &UPauseMenu::OnSlotPressed);
	gameManager = Cast<UGameManager>(GetGameInstance());
}

void UPauseMenu::OnSlotFocused(UMainMenuSlot* PauseMenuSlot, bool isFocused)
{
	if (isFocused)
	{
		if (FocusedPauseMenuSlot)
		{
			FocusedPauseMenuSlot->SetHighlightState(false);
		}
		FocusedPauseMenuSlot = PauseMenuSlot;
		if (FocusedPauseMenuSlot)
		{
			FocusedPauseMenuSlot->SetHighlightState(true);
		}
	}
	else if (MainMenuSlot)
	{
		PauseMenuSlot->SetHighlightState(false);
	}
}

void UPauseMenu::OnSlotPressed(UMainMenuSlot * PauseMenuSlot)
{
	if (*PauseMenuSlot->GetName() == FString("ResumeGameSlot"))
	{
		gameManager->changeGameStateManager->OnChangeState.Broadcast(EStatesOfGame::Running);
	}
	else if (*PauseMenuSlot->GetName() == FString("MainMenuSlot"))
	{
		UWidgetLayoutLibrary::RemoveAllWidgets(this);
		UGameplayStatics::OpenLevel(GetWorld(), "Lvl_MainMenu");
	}
	else if (*PauseMenuSlot->GetName() == FString("ExitGameSlot"))
	{
		TEnumAsByte<EQuitPreference::Type> QuitPreference = EQuitPreference::Quit;
		UKismetSystemLibrary::QuitGame(this, UGameplayStatics::GetPlayerController(GetWorld(), 0), QuitPreference, true);
	}
}

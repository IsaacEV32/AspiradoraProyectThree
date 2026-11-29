// Fill out your copyright notice in the Description page of Project Settings.


#include "Menus/MainMenu.h"
#include "Kismet/GameplayStatics.h"
#include "MenuPlayerController.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Menus/MainMenuSlot.h"

void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	if (!NewGameSlot)
	{
		UE_LOG(LogTemp, Error, TEXT("NewGameSlot is NULL!"));
		return;
	}
	NewGameSlot->OnFocused.AddUObject(this, &UMainMenu::OnSlotFocused);
	NewGameSlot->OnPressed.AddUObject(this, &UMainMenu::OnSlotPressed);
	NewGameSlot->SetFocus();

	ExitGameSlot->OnFocused.AddUObject(this, &UMainMenu::OnSlotFocused);
	ExitGameSlot->OnPressed.AddUObject(this, &UMainMenu::OnSlotPressed);


}

void UMainMenu::OnSlotFocused(UMainMenuSlot * MainMenuSlot, bool isFocused)
{
	UE_LOG(LogTemp, Warning, TEXT("Focused %s %d"), *MainMenuSlot->GetName(), isFocused);
	if (isFocused)
	{
		if (FocusedMainMenuSlot)
		{
			FocusedMainMenuSlot->SetHighlightState(false);
		}
		FocusedMainMenuSlot = MainMenuSlot;
		if (FocusedMainMenuSlot)
		{
			FocusedMainMenuSlot->SetHighlightState(true);
		}
	}
	else if (MainMenuSlot)
	{
		MainMenuSlot->SetHighlightState(false);
	}
}

void UMainMenu::OnSlotPressed(UMainMenuSlot * MainMenuSlot)
{
	UE_LOG(LogTemp, Error, TEXT("Pressed %s"), *MainMenuSlot->GetName());
	if (*MainMenuSlot->GetName() == FString("NewGameSlot"))
	{
		UE_LOG(LogTemp, Error, TEXT("Pressed %s"), *MainMenuSlot->GetName());
		AMenuPlayerController* playerController = Cast<AMenuPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
		playerController->SetInputMode(FInputModeGameOnly());
		playerController->SetShowMouseCursor(false);
		UWidgetLayoutLibrary::RemoveAllWidgets(this);
		UGameplayStatics::OpenLevel(GetWorld(), "Lvl_ThirdPerson");
	}
	else if (*MainMenuSlot->GetName() == FString("ExitGameSlot"))
	{
		TEnumAsByte<EQuitPreference::Type> QuitPreference = EQuitPreference::Quit;
		UKismetSystemLibrary::QuitGame(this, UGameplayStatics::GetPlayerController(GetWorld(), 0), QuitPreference, true);
	}
}

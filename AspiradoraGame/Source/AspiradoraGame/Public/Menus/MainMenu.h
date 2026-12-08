// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenu.generated.h"

/**
 * 
 */
class UMainMenuSlot;

UCLASS()
class ASPIRADORAGAME_API UMainMenu : public UUserWidget
{
	GENERATED_BODY()
	
	
protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "UI")
	TObjectPtr<UMainMenuSlot> NewGameSlot;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "UI")
	TObjectPtr<UMainMenuSlot> ExitGameSlot;

	TObjectPtr<UMainMenuSlot> FocusedMainMenuSlot;

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnSlotFocused(UMainMenuSlot* MainMenuSlot, bool isFocused);

	UFUNCTION()
	void OnSlotPressed(UMainMenuSlot* MainMenuSlot);



	
};

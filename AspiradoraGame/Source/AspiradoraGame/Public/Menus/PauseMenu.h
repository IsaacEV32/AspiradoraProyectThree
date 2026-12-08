// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Public/GameManager.h"
#include "PauseMenu.generated.h"

/**
 * 
 */

class UMainMenuSlot;

UCLASS()
class ASPIRADORAGAME_API UPauseMenu : public UUserWidget
{
	GENERATED_BODY()
protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "UI")
	TObjectPtr<UMainMenuSlot> ResumeGameSlot;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "UI")
	TObjectPtr<UMainMenuSlot> MainMenuSlot;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "UI")
	TObjectPtr<UMainMenuSlot> ExitGameSlot;

	TObjectPtr<UMainMenuSlot> FocusedPauseMenuSlot;

	UGameManager* gameManager;

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnSlotFocused(UMainMenuSlot* PauseMenuSlot, bool isFocused);

	UFUNCTION()
	void OnSlotPressed(UMainMenuSlot* PauseMenuSlot);
	
	
};

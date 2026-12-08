// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MenuPlayerController.generated.h"

class UMainMenu;
/**
 * 
 */
UCLASS()
class ASPIRADORAGAME_API AMenuPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UMainMenu> MainMenuClass;

	TObjectPtr<UMainMenu> MainMenu;

protected:
	virtual void BeginPlay() override;
	
	
};

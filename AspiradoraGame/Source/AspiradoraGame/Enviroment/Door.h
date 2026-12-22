// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Delegates/Delegate.h"
#include "Door.generated.h"

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActivate, bool, isActivated);

UCLASS()
class ASPIRADORAGAME_API ADoor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADoor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UFUNCTION()
	void ChangeDoorState(bool changeCondition);

	UPROPERTY(EditAnywhere, Category = "Switch")
	FOnActivate OnActivate;
private:
	bool hasActivated;
	//// Called every frame
	//virtual void Tick(float DeltaTime) override;



};

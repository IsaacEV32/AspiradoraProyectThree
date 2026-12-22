// Fill out your copyright notice in the Description page of Project Settings.


#include "Enviroment/Door.h"


// Sets default values
ADoor::ADoor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	hasActivated = false;
}

// Called when the game starts or when spawned
void ADoor::BeginPlay()
{
	Super::BeginPlay();
	OnActivate.AddUniqueDynamic(this, &ADoor::ChangeDoorState);
}

void ADoor::ChangeDoorState(bool changeCondition)
{
	hasActivated = changeCondition;
	if (hasActivated)
	{
		
		UE_LOG(LogTemp, Warning, TEXT("Door Closed"));

	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Door Open"));
	}
}

//// Called every frame
//void ADoor::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}


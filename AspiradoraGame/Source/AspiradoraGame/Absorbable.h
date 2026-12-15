// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Absorbable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UAbsorbable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ASPIRADORAGAME_API IAbsorbable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	//Se puede absorber?
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Aspiradora")
	bool CanBeAbsorbed(AActor* Absorber);

	//Al ser aspirado
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Aspiradora")
	void OnAbsorbed(AActor* Absorber);

	//He sido expulsado
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Aspiradora")
	void OnReleasedObject(AActor* Absorber);

	virtual bool CanBeAbsorbed_Implementation(AActor* object);
	virtual void OnAbsorbed_Implementation(AActor* object);
	virtual void OnReleasedObject_Implementation(AActor* object);
};

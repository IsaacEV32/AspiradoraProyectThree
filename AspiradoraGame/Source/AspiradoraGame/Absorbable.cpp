// Fill out your copyright notice in the Description page of Project Settings.


#include "Absorbable.h"

// Add default functionality here for any IAbsorbable functions that are not pure virtual.
bool IAbsorbable::CanBeAbsorbed_Implementation(AActor* object)
{
	return true;
}

void IAbsorbable::OnAbsorbed_Implementation(AActor* object)
{
}

void IAbsorbable::OnReleasedObject_Implementation(AActor* object)
{
}
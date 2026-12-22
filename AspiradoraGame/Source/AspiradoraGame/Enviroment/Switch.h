// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Door.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Switch.generated.h"

UCLASS()
class ASPIRADORAGAME_API ASwitch : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASwitch();
	UFUNCTION()
	void OnActorOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnActorOverlapEnd(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	UPROPERTY(EditAnywhere)
	UBoxComponent* collisionArea;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Switch")
	ADoor* doorToOpen;
	UPROPERTY(VisibleAnywhere, Category="Mesh")
	TObjectPtr<UStaticMeshComponent> meshSwitch;
	//// Called every frame
	//virtual void Tick(float DeltaTime) override;

	
	
};

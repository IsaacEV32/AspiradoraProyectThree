// Fill out your copyright notice in the Description page of Project Settings.


#include "Enviroment/Switch.h"


// Sets default values
ASwitch::ASwitch()
{
	PrimaryActorTick.bCanEverTick = false;

	meshSwitch = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshSwitch"));
	RootComponent = meshSwitch;

	collisionArea = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionArea"));
	collisionArea->InitBoxExtent(FVector(60.0f, 60.0f, 60.0f));
	collisionArea->SetupAttachment(meshSwitch);



}
// Called when the game starts or when spawned
void ASwitch::BeginPlay()
{
	Super::BeginPlay();
	collisionArea->OnComponentBeginOverlap.AddUniqueDynamic(this, &ASwitch::OnActorOverlapBegin);
	collisionArea->OnComponentEndOverlap.AddUniqueDynamic(this, &ASwitch::OnActorOverlapEnd);


}

void ASwitch::OnActorOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherComp != nullptr))
	{
		if (IsValid(doorToOpen))
		{
			doorToOpen->OnActivate.Broadcast(true);
		}
		else
		{
			FString nameActor = (TEXT("There is no door attached in %s"), GetActorLabel());
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, *nameActor);
		}
	}
}

void ASwitch::OnActorOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherComp != nullptr))
	{
		if (IsValid(doorToOpen))
		{
			doorToOpen->OnActivate.Broadcast(false);
		}
		else
		{
			FString nameActor = (TEXT("There is no door atached in %s"), GetActorLabel());
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, *nameActor);
		}
	}
}


//// Called every frame
//void ASwitch::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}


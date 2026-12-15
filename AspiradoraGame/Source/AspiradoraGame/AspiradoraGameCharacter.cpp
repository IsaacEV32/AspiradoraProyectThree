// Copyright Epic Games, Inc. All Rights Reserved.

#include "AspiradoraGameCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "Components/PrimitiveComponent.h"
#include "DrawDebugHelpers.h"
#include "Absorbable.h"
#include "AspiradoraGame.h"


UE_DEFINE_GAMEPLAY_TAG(TAG_Player, "Player");

AAspiradoraGameCharacter::AAspiradoraGameCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	//Set default values for dash
	canDash = true;
	dashDistance = 6000.0f;
	dashCooldown = 0.5f;
	dashStop = 0.1f;

	maxLife = 3;
	life = 3;
	onLifeChange.Broadcast(life, maxLife);

	InteractableTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Player")));
	//Aspiradora: 2 huecos vacios
	charges.Init(nullptr, numCharges);
	absorbRange = 150.f;
	absorbRadius = 120.f;
	releaseForce = 1200.f;
	showAbsorbDebug = true;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}
void AAspiradoraGameCharacter::BeginPlay()
{
	Super::BeginPlay();
	onLifeChange.AddUniqueDynamic(Cast<UGameManager>(GetGameInstance()), &UGameManager::OnLifeChanged);
	Cast<AStatesOfGame>(UGameplayStatics::GetGameState(GetWorld()))->OnChangeState.Broadcast(EStatesOfGame::Running);
	OnTakeAnyDamage.AddDynamic(this, &AAspiradoraGameCharacter::TakeDamage);
	maxLife = 3;
	life = 3;

	charges.SetNum(numCharges);
}
void AAspiradoraGameCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAspiradoraGameCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AAspiradoraGameCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAspiradoraGameCharacter::Look);

		// Dashing
		EnhancedInputComponent->BindAction(DashAction, ETriggerEvent::Started, this, &AAspiradoraGameCharacter::DoDash);

		//Aspiradora
		EnhancedInputComponent->BindAction(AbsorbAction, ETriggerEvent::Started, this, &AAspiradoraGameCharacter::TryAbsorb);
		EnhancedInputComponent->BindAction(ReleaseAction, ETriggerEvent::Started, this, &AAspiradoraGameCharacter::DoRelease);
		
		//Menus
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &AAspiradoraGameCharacter::InvokePauseMenu);
	}
	else
	{
		UE_LOG(LogAspiradoraGame, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AAspiradoraGameCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AAspiradoraGameCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AAspiradoraGameCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AAspiradoraGameCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AAspiradoraGameCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AAspiradoraGameCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}
void AAspiradoraGameCharacter::DoDash()
{
	if (canDash)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("I dashed"));
		GetCharacterMovement()->BrakingFrictionFactor = 0.f;
		LaunchCharacter(FVector(GetCharacterMovement()->GetForwardVector().X, GetCharacterMovement()->GetForwardVector().Y, 0).GetSafeNormal() * dashDistance, true, true);
		canDash = false;
		/*
		// could check if World is valid
		UWorld* World = GetWorld();

		const float CurrentFOV = FollowCamera->FieldOfView;
		const float InterpSpeed = 2.0f;
		FollowCamera->FieldOfView = FMath::FInterpTo(CurrentFOV,
			100.0f,
			World->GetTimeSeconds(),
			InterpSpeed);
		*/
		GetWorldTimerManager().SetTimer(unusedHandle, this, &AAspiradoraGameCharacter::StopDashing, dashStop, false);
	}
}
void AAspiradoraGameCharacter::InvokePauseMenu()
{
	if (!Cast<AStatesOfGame>(UGameplayStatics::GetGameState(GetWorld()))->isPaused)
	{
		Cast<AStatesOfGame>(UGameplayStatics::GetGameState(GetWorld()))->OnChangeState.Broadcast(EStatesOfGame::Pause);
		return;
	}
	else
	{
		Cast<AStatesOfGame>(UGameplayStatics::GetGameState(GetWorld()))->OnChangeState.Broadcast(EStatesOfGame::Running);
		return;
	}
}
void AAspiradoraGameCharacter::StopDashing()
{
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->BrakingFrictionFactor = 2.f;
	/*
	// could check if World is valid
	UWorld* World = GetWorld();
	const float CurrentFOV = FollowCamera->FieldOfView;
	const float InterpSpeed = 2.0f;
	FollowCamera->FieldOfView = FMath::FInterpTo(CurrentFOV,
		90.0f,
		World->GetTimeSeconds(),
		InterpSpeed);
	FollowCamera->SetFieldOfView(90.0f);
	*/
	GetWorldTimerManager().SetTimer(unusedHandle, this, &AAspiradoraGameCharacter::ResetDash, dashCooldown, false);
}
void AAspiradoraGameCharacter::ResetDash()
{
	canDash = true;
}

int32& AAspiradoraGameCharacter::GetCurrentLife()
{
	return life;
}
void AAspiradoraGameCharacter::TakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	ReceiveDamage(FMath::RoundToInt(Damage));
}

void AAspiradoraGameCharacter::ReceiveDamage(int amount)
{
	if (IsDead() || amount <= 0)
	{
		return;
	}

	life = FMath::Clamp(life - amount, 0, maxLife);
	onLifeChange.Broadcast(life, maxLife);

	if (life <= 0)
	{
		if (!canDash)
		{
			StopDashing();
		}

		GetCharacterMovement()->StopMovementImmediately();

		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			DisableInput(PC);
		}
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Me DEAD"));

		OnDeath();

		Cast<AStatesOfGame>(UGameplayStatics::GetGameState(GetWorld()))->OnChangeState.Broadcast(EStatesOfGame::Dead);

	}
}

void AAspiradoraGameCharacter::Heal(int amount)
{
	if (IsDead() || amount <= 0)
	{
		return;
	}

	life = FMath::Clamp(life + amount, 0, maxLife);
	onLifeChange.Broadcast(life, maxLife);
}

int AAspiradoraGameCharacter::GetChargesCount() const
{
	int count = 0;
	for (const TObjectPtr<AActor>& charge : charges)
	{
		if (IsValid(charge))
		{
			count++;
		}
	}
	return count;
}

void AAspiradoraGameCharacter::TryAbsorb()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("I TRY ABSORB"));

	if (IsDead())
	{
		return;
	}

	if (IsVacuumFull())
	{
		//Efecto de algun tipo
		return;
	}

	//Esfera buscar absorbable
	const FVector Center = GetActorLocation() + GetActorForwardVector() * absorbRange;

	TArray<FOverlapResult> posibleObjects;
	//Ingonor el propio personaje
	FCollisionQueryParams Params(SCENE_QUERY_STAT(VacuumAbsorb), false, this); 

	GetWorld()->OverlapMultiByObjectType(
		posibleObjects,
		Center,
		FQuat::Identity,
		FCollisionObjectQueryParams(FCollisionObjectQueryParams::AllObjects),
		FCollisionShape::MakeSphere(absorbRadius),
		Params);

	//Debug para ver el la bola que absorve
	if (showAbsorbDebug)
	{
		DrawDebugSphere(GetWorld(), Center, absorbRadius, 16, FColor::Cyan, false, 1.f);
	}

	AActor* Closest = nullptr;
	float ClosestDistSq = TNumericLimits<float>::Max();

	//Por cada posible objeto comprobamos si es apto para ser absorvido 
	for (const FOverlapResult& object : posibleObjects)
	{
		AActor* absorbable = object.GetActor();

		//Si no es un objeto que hereda de Absorbable por c++ o por blueprint salta al siguiente
		if (!IsValid(absorbable) || !absorbable->Implements<UAbsorbable>() || charges.Contains(absorbable))
		{
			continue;
		}

		//Si no se puede absorber salta al siguiente
		if (!IAbsorbable::Execute_CanBeAbsorbed(absorbable, this))
		{
			//Aqui podria ir efecto de todavia no se puede absorber 
			continue;
		}

		//Pilla el mas cercano
		const float DistSq = FVector::DistSquared(GetActorLocation(), absorbable->GetActorLocation());
		if (DistSq < ClosestDistSq)
		{
			ClosestDistSq = DistSq;
			Closest = absorbable;
		}
	}

	if (Closest)
	{
		Absorb(Closest);
	}
}

bool AAspiradoraGameCharacter::Absorb(AActor* Target)
{
	//Buscar el primer hueco libre
	int32 slot = INDEX_NONE;
	for (int32 i = 0; i < charges.Num(); i++)
	{
		if (!IsValid(charges[i]))
		{
			slot = i;
			break;
		}
	}

	if (slot == INDEX_NONE)
	{
		return false;
	}

	//Apagar fisicas
	bool bHadPhysics = false;
	if (UPrimitiveComponent* Prim = Cast<UPrimitiveComponent>(Target->GetRootComponent()))
	{
		bHadPhysics = Prim->IsSimulatingPhysics();
		Prim->SetSimulatePhysics(false);
	}

	//Desactivar colisiones y tick y ocultarlo
	Target->SetActorHiddenInGame(true);
	Target->SetActorEnableCollision(false);
	Target->SetActorTickEnabled(false);

	//Guardo el objeto en su slot de carga
	charges[slot] = Target;

	//Llamo al evento de a absorver de mi player y del objeto
	IAbsorbable::Execute_OnAbsorbed(Target, this);
	OnObjectAbsorbed(Target);

	return true;
}

void AAspiradoraGameCharacter::DoRelease()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("I TRY RELEASE"));
	if (IsDead())
	{
		return;
	}

	AActor* object = Release();

	if (object == nullptr) 
	{
		//Efecto de no cargas
		return;
	}

	//Llamamos al evento OnRelease del player y del objeto
	IAbsorbable::Execute_OnReleasedObject(object, this);
	OnObjectReleased(object);

	//ApplyFisicsTo(object);

}

AActor* AAspiradoraGameCharacter::Release()
{
	AActor* object = nullptr;

	if (GetChargesCount() < 1) return object;

	for (int32 i = charges.Num() - 1; i >= 0; i--)
	{
		//Si el hueco no es nulo y es valido se selecciona
		if (charges[i] != nullptr && IsValid(charges[i]))
		{
			object = charges[i];
			charges[i] = nullptr;

			//Colocarlo delante del personaje
			const FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 120.f + FVector(0.f, 0.f, 50.f);
			object->SetActorLocation(SpawnLocation, false, nullptr, ETeleportType::TeleportPhysics);

			//Volver a mostrarlo y activarlo
			object->SetActorHiddenInGame(false);
			object->SetActorEnableCollision(true);
			object->SetActorTickEnabled(true);

			return object;
		}
	}
	return object;
}

//void AAspiradoraGameCharacter::ApplyFisicsTo(AActor* actor)
//{
	//Do fisics things
//}
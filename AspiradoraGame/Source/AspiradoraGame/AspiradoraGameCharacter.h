// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "NativeGameplayTags.h"
#include "GameplayTagContainer.h"
#include "Public/GameManager.h"
#include "AspiradoraGamePlayerController.h"
#include "AspiradoraGameCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Player);

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLifeChange, int, life, int, maxLife);

UCLASS(abstract)
class AAspiradoraGameCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	

	
protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* DashAction;

	//Absorber con la aspiradora
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* AbsorbAction;

	//Expular objeto absorvido
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ReleaseAction;
	UPROPERTY(EditAnywhere, Category = "UI")
	UInputAction* PauseAction;

public:

	/** Constructor */
	AAspiradoraGameCharacter();	

protected:

	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	virtual void TakeDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoDash();

	UFUNCTION(BlueprintCallable, Category = "UI")
	virtual void InvokePauseMenu();

	UFUNCTION()
	void StopDashing();

	UFUNCTION()
	void ResetDash();

	UFUNCTION()
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Life")
	void ReceiveDamage(int Amount);

	UFUNCTION(BlueprintCallable, Category = "Life")
	void Heal(int Amount);

	UFUNCTION(BlueprintPure, Category = "Life")
	bool IsDead() const { return life <= 0; }

	//Evento muerte
	UFUNCTION(BlueprintImplementableEvent, Category = "Life")
	void OnDeath();

	UFUNCTION()
	int32& GetCurrentLife();

	//Absorve el objeto
	UFUNCTION(BlueprintCallable, Category = "Aspiradora")
	bool Absorb(AActor* Target);

	//Busca objetos absorbilbes
	UFUNCTION(BlueprintCallable, Category = "Aspiradora")
	void TryAbsorb();

	//Expulsa el ultimo objeto absorvido
	UFUNCTION(BlueprintCallable, Category = "Aspiradora")
	AActor* Release();

	//Lo que llama el boton de expulsar (lo ue llamara el BindAction, necesita ser void)
	UFUNCTION(BlueprintCallable, Category = "Aspiradora")
	void DoRelease();

	//Devuelve la cantidad de huecos usados en cargas
	UFUNCTION(BlueprintPure, Category = "Aspiradora")
	int GetChargesCount() const;

	//Devuelve si esta llena la aspiradora (los 2 huecos usados)
	UFUNCTION(BlueprintPure, Category = "Aspiradora")
	bool IsVacuumFull() const { return GetChargesCount() >= numCharges; }

	//Evento Abosrber
	UFUNCTION(BlueprintImplementableEvent, Category = "Aspiradora")
	void OnObjectAbsorbed(AActor* Object);

	//Evento Expulsar
	UFUNCTION(BlueprintImplementableEvent, Category = "Aspiradora")
	void OnObjectReleased(AActor* Object);

	//UFUNCTION(BlueprintPure, Category = "Aspiradora")
	//void ApplyFisicsTo(AActor* Object);

public:

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	FGameplayTagContainer InteractableTags;

	///////////

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life", meta = (ClampMin = "1"))
	int maxLife;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life", meta = (ClampMin = "0"))
	int life;


	//Delegate for any change in the players health
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life")
	FOnLifeChange onLifeChange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager")
	UGameManager* gameManager;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PauseMenu")
	AAspiradoraGamePlayerController* playerController;
	UPROPERTY(EditAnywhere)
	float dashDistance;

	UPROPERTY(EditAnywhere)
	float dashCooldown;

	UPROPERTY()
	bool canDash;

	UPROPERTY(EditAnywhere)
	float dashStop;

	UPROPERTY()
	FTimerHandle unusedHandle;

	//Numero de cargas de la aspiradora
	static constexpr int32 numCharges = 2;

	//Objetos absorbidos:  hueco vacio = nullptr
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Aspiradora")
	TArray<TObjectPtr<AActor>> charges;

	//Distancia delante del personaje a la que busca objetos
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aspiradora", meta = (ClampMin = "0"))
	float absorbRange;

	//Radio de la esfera de busqueda
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aspiradora", meta = (ClampMin = "1"))
	float absorbRadius;

	//Fuerza con la que sale el objeto al expulsarlo
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aspiradora", meta = (ClampMin = "0"))
	float releaseForce;

	//Dibuja la esfera de busqueda al aspirar
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aspiradora")
	bool showAbsorbDebug;
};


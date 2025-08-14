// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EOPawn.generated.h"

class UActionPawnComponent;
class UCapsuleComponent;
struct FInputActionValue;
class UCameraComponent;
class UInputAction;
class UPawnMovementComponent;


/**
 * Class that provides player representation in app. Implements control over character and camera.
 */
UCLASS()
class ELISTRATOVOBJECTS_API AEOPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AEOPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
	
	/** Called for action input */
	void Action(const FInputActionValue& Value);

	/** Called for toggle input mode */
	void ToggleInputMode(const FInputActionValue& Value);
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;
	
	/** Capsule for collision and movement */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Pawn, meta=(AllowPrivateAccess = "true"))
	UCapsuleComponent* CapsuleComponent;

	/** Light pawn movement to avoid use heavy character movement */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Pawn, meta=(AllowPrivateAccess = "true"))
	UPawnMovementComponent* MovementComponent;
	
	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	/** Action Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ActionAction;

	/** Action Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ToggleInputModeAction;

	/** Action Input Action */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Action, meta = (AllowPrivateAccess = "true"))
	UActionPawnComponent* ActionPawnComponent;

private:
	/** Toggle var for change input mode */
	bool bIsGameOnlyInput = true;
};

// Fill out your copyright notice in the Description page of Project Settings.


#include "EOPawn.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "ElistratovObjects/Actions/ActionPawnComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/PawnMovementComponent.h"

// Sets default values
AEOPawn::AEOPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create and set CapsuleComponent
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	CapsuleComponent->InitCapsuleSize(55.f, 96.0f);
	CapsuleComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	CapsuleComponent->SetSimulatePhysics(true);
	CapsuleComponent->SetEnableGravity(true);				// Needed to disable fly ability from PawnMovementComponent
	CapsuleComponent->SetConstraintMode(EDOFMode::Default);
	CapsuleComponent->BodyInstance.bOverrideMass = true;
	CapsuleComponent->BodyInstance.SetMassOverride(100.f);
	CapsuleComponent->BodyInstance.bLockXRotation = true;	// Needed for correct capsule and camera positions when pawn moves
	CapsuleComponent->BodyInstance.bLockYRotation = true;
	
	RootComponent = CapsuleComponent;

	// Create and set MovementComponent
	MovementComponent = CreateDefaultSubobject<UPawnMovementComponent, UFloatingPawnMovement>(TEXT("Movement"));
	MovementComponent->UpdatedComponent = CapsuleComponent;
		
	// Create and set CameraComponent
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(CapsuleComponent);
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f)); // Position the camera
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	// Create a ActionPawnComponent
	ActionPawnComponent = CreateDefaultSubobject<UActionPawnComponent>(TEXT("Action"));
}

// Called when the game starts or when spawned
void AEOPawn::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AEOPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AEOPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AEOPawn::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AEOPawn::Look);
		EnhancedInputComponent->BindAction(ActionAction, ETriggerEvent::Triggered, this, &AEOPawn::Action);
		EnhancedInputComponent->BindAction(ToggleInputModeAction, ETriggerEvent::Triggered, this, &AEOPawn::ToggleInputMode);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system."), *GetNameSafe(this));
	}
	
}

// Called when player use Move action (WASD, Arrows or left gamepad stick)
void AEOPawn::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add movement
		AddMovementInput(
			GetActorForwardVector(),
			MovementVector.Y);
		AddMovementInput(
			GetActorRightVector(),
			MovementVector.X);
		
#if WITH_EDITOR
		GEngine->AddOnScreenDebugMessage(1, -1, FColor::Red,
			FString::Printf(TEXT("Move Direction: '%f', '%f'"), MovementVector.Y, MovementVector.X));
#endif
	}
	
}

// Called when player use Look action (Mouse or right gamepad stick)
void AEOPawn::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
	
}

// Called when player use Action action (E or gamepad face down button)
void AEOPawn::Action(const FInputActionValue& Value)
{
	//Call Action in special component
	ActionPawnComponent->ActionPawn();
}

// Called when player toggle InputMode (RMB or gamepad face right button)
void AEOPawn::ToggleInputMode(const FInputActionValue& Value)
{
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()); PlayerController != nullptr)
	{
		if (bIsGameOnlyInput)
		{
			PlayerController->SetInputMode(FInputModeGameAndUI());
			PlayerController->bShowMouseCursor = true;
		}
		else
		{
			PlayerController->SetInputMode(FInputModeGameOnly());
			PlayerController->bShowMouseCursor = false;
		}
		
		bIsGameOnlyInput = !bIsGameOnlyInput;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed get PlayerController! (Should never be here)"));
	}
}

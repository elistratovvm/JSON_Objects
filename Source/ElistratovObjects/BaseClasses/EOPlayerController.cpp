// Fill out your copyright notice in the Description page of Project Settings.


#include "EOPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "ElistratovObjects/Objects/ObjectsHandler.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/KismetSystemLibrary.h"

AEOPlayerController::AEOPlayerController()
{
	ObjectsHandler = CreateDefaultSubobject<UObjectsHandler>("ObjectsHandler");
}

void AEOPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// get the enhanced input subsystem
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		// add the mapping context so we get controls
		Subsystem->AddMappingContext(InputMappingContext, 0);
	}
	
	ObjectsHandler->SpawnObjectsFromJson();
	CreateUIWidget();
}

// Called for save objects in JSON and exit game
void AEOPlayerController::EndGame_Implementation()
{
	bool bOutSuccess = false;
	
	ObjectsHandler->CreateJsonFromObjects(bOutSuccess);

	if (!bOutSuccess)
	{
		return;
	}

	UKismetSystemLibrary::QuitGame(GetWorld(), this, EQuitPreference::Quit, true);
}

void AEOPlayerController::CreateUIWidget()
{
	if (UIWidgetClass)
	{
		UIWidget = CreateWidget<UUserWidget>(this, UIWidgetClass);

		if (UIWidget)
		{
			UIWidget->AddToViewport();
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Widget Class Error"));
		}
	}
}

TArray<AObjectFromJson*> AEOPlayerController::GetObjectsArray_Implementation() const
{
	return ObjectsHandler->GetObjectsArray();
}

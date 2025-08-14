// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ControllerInterface.h"
#include "GameFramework/PlayerController.h"
#include "EOPlayerController.generated.h"

class UObjectsHandler;
class AObjectFromJson;
class UInputMappingContext;

/**
 * The class implements connection of MappingContext and creation of UI
 */
UCLASS()
class ELISTRATOVOBJECTS_API AEOPlayerController : public APlayerController, public IControllerInterface
{
	GENERATED_BODY()

public:
	AEOPlayerController();
	
protected:
	virtual void BeginPlay() override;
	
	/** Input Mapping Context to be used for player input */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputMappingContext* InputMappingContext;

	/** Class of UI widget */ 
	UPROPERTY(EditDefaultsOnly, Category = Menu)
	TSubclassOf<UUserWidget> UIWidgetClass;

	/** Called when player trigger "End Session" button */
	UFUNCTION(BlueprintCallable)
	void EndGame_Implementation();

private:
	/** Component that spawn, read and write JSON objects */
	UPROPERTY()
	UObjectsHandler* ObjectsHandler;

	/** UI widget. Now just saved */
	UPROPERTY()
	UUserWidget* UIWidget;

	/** Called on begin play for create UI widget */
	void CreateUIWidget();

public:
	/** Called in UI widget for fill objects view */
	UFUNCTION(BlueprintCallable, Category = JsonObjects)
	virtual TArray<AObjectFromJson*> GetObjectsArray_Implementation() const override;
};

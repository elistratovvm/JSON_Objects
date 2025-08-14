// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ObjectsHandler.generated.h"

class AObjectFromJson;
class UJsonStructReadWriter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ELISTRATOVOBJECTS_API UObjectsHandler : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UObjectsHandler();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	/** Current game path */
	FString ProjectPath;

	/** Game path + path to JSON (Predetermined) */
	FString JSONPath;

	/** Component for read and write JSON to structure and back */
	UPROPERTY()
	UJsonStructReadWriter* JsonStructIO;

	/** Spawned objects */
	UPROPERTY()
	TArray<AObjectFromJson*> ObjectsArray;

public:
	/** Called when game is started */
	void SpawnObjectsFromJson();

	/** Called when game is ended */
	void CreateJsonFromObjects(bool& bOutSuccess);

	/** Check ControllerInterface.h */
	TArray<AObjectFromJson*> GetObjectsArray() const;
};

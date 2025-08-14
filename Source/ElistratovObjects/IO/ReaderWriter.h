// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ReaderWriter.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ELISTRATOVOBJECTS_API UReaderWriter : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UReaderWriter();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Read text format file as a FString */
	static FString ReadStringFromFile(FString FilePath, bool& bOutSuccess);
	
	/** Write FString to file */
	static void WriteStringToFile(FString FilePath, FString StringToWrite, bool& bOutSuccess);	
};

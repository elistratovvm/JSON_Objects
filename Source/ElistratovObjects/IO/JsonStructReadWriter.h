// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ReaderWriter.h"
#include "ElistratovObjects/Objects/StructsObjectFromJson.h"
#include "JsonStructReadWriter.generated.h"

/**
 * 
 */
UCLASS()
class ELISTRATOVOBJECTS_API UJsonStructReadWriter : public UReaderWriter
{
	GENERATED_BODY()

public:
	/** Read JSON format file to FString */
	static TSharedPtr<FJsonObject> ReadJsonFromFile(FString FilePath, bool& bOutSuccess);

	/** Write JSON object to file */
	static void WriteJsonToFile(FString FilePath, TSharedPtr<FJsonObject> JsonToWrite, bool& bOutSuccess);

	/** Read JSON with Test Task format to special struct */
	UFUNCTION(BlueprintCallable)
	FJsonObjects ReadObjectsStructFromJsonFile(FString FilePath, bool& bOutSuccess);

	/** Write struct to JSON file with Test Task format */
	UFUNCTION(BlueprintCallable)
	void WriteObjectsStructToJsonFile(FString FilePath, FJsonObjects StructToWrite, bool& bOutSuccess);
};

// Fill out your copyright notice in the Description page of Project Settings.


#include "JsonStructReadWriter.h"
#include "JsonObjectConverter.h"

// Read JSON from FilePath
TSharedPtr<FJsonObject> UJsonStructReadWriter::ReadJsonFromFile(FString FilePath, bool& bOutSuccess)
{
	FString JsonString = ReadStringFromFile(FilePath, bOutSuccess);
	
	if(!bOutSuccess)
	{
		return nullptr;
	}

	TSharedPtr<FJsonObject> JsonObject;

	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(JsonString), JsonObject))
	{
		bOutSuccess = false;
		UE_LOG(LogTemp, Error, TEXT("Json serialize failed: %s!"), *JsonString);

		return nullptr;
	}
	
	UE_LOG(LogTemp, Log, TEXT("Json read success: %s."), *FilePath);
	
	return JsonObject;
}

// Write JSON to FilePath
void UJsonStructReadWriter::WriteJsonToFile(FString FilePath, TSharedPtr<FJsonObject> JsonToWrite, bool& bOutSuccess)
{
	FString JsonString;

	if(!FJsonSerializer::Serialize(
		JsonToWrite.ToSharedRef(),
		TJsonWriterFactory<>::Create(&JsonString, 0)))
	{
		bOutSuccess = false;
		UE_LOG(LogTemp, Error, TEXT("Write Json failed! Json is not valid."))

		return;
	}

	WriteStringToFile(FilePath, JsonString, bOutSuccess);

	if(!bOutSuccess)
	{
		return;
	}
	
	UE_LOG(LogTemp, Log, TEXT("File write success: %s"), *FilePath);
}

// Read special Task Test format JSON and write it to special struct
FJsonObjects UJsonStructReadWriter::ReadObjectsStructFromJsonFile(FString FilePath, bool& bOutSuccess)
{
	TSharedPtr<FJsonObject> JsonObject = ReadJsonFromFile(FilePath, bOutSuccess);

	if(!bOutSuccess)
	{
		return FJsonObjects();
	}

	FJsonObjects JsonableObject;

	if(!FJsonObjectConverter::JsonObjectToUStruct<FJsonObjects>(JsonObject.ToSharedRef(), &JsonableObject))
	{
		bOutSuccess = false;
		UE_LOG(LogTemp, Error, TEXT("Json object conversion failed! Json format differs with struct format."));
		
		return FJsonObjects();
	}
	
	bOutSuccess = true;
	UE_LOG(LogTemp, Log, TEXT("Read struct from Json success: %s"), *FilePath);
	
	return JsonableObject;
}

// Write special struct to JSON format
void UJsonStructReadWriter::WriteObjectsStructToJsonFile(FString FilePath, FJsonObjects StructToWrite,
	bool& bOutSuccess)
{
	TSharedPtr<FJsonObject> JsonObject = FJsonObjectConverter::UStructToJsonObject(StructToWrite);

	if(JsonObject == nullptr)
	{
		bOutSuccess = false;
		UE_LOG(LogTemp, Error, TEXT("Struct conversion failed!"));

		return;
	}

	WriteJsonToFile(FilePath, JsonObject.ToSharedRef(), bOutSuccess);
}

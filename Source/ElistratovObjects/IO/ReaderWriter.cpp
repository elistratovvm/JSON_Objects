// Fill out your copyright notice in the Description page of Project Settings.


#include "ReaderWriter.h"

// Sets default values for this component's properties
UReaderWriter::UReaderWriter()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;	//Disable tick because it is not needed
}


// Called when the game starts
void UReaderWriter::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UReaderWriter::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// Read text format file from FilePath
FString UReaderWriter::ReadStringFromFile(FString FilePath, bool& bOutSuccess)
{
	if(!FPlatformFileManager::Get().GetPlatformFile().FileExists(*FilePath))
	{
		bOutSuccess = false;
		UE_LOG(LogTemp, Error, TEXT("No such file or directory: %s!"), *FilePath);
		
		return "";
	}
	
	FString RetString = "";

	if(!FFileHelper::LoadFileToString(RetString, *FilePath))
	{
		bOutSuccess = false;
		UE_LOG(LogTemp, Error, TEXT("File not readable: %s!"), *FilePath);
		
		return "";
	}

	bOutSuccess = true;
	UE_LOG(LogTemp, Log, TEXT("File read success: %s."), *FilePath);
	
	return RetString;
}

// Write FString to file in FilePath
void UReaderWriter::WriteStringToFile(FString FilePath, FString StringToWrite, bool& bOutSuccess)
{
	if(!FFileHelper::SaveStringToFile(StringToWrite, *FilePath))
	{
		bOutSuccess = false;
		UE_LOG(LogTemp,
			Error,
			TEXT("File not written to path: %s! File or folder is read only, or path is invalid."),
			*FilePath);
		
		return;
	}

	bOutSuccess = true;
	UE_LOG(LogTemp, Log, TEXT("File write success: %s"), *FilePath);
	
}
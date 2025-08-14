// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectsHandler.h"
#include "ElistratovObjects/IO/JsonStructReadWriter.h"
#include "ElistratovObjects/Objects/JsonObjectModelInterface.h"
#include "ElistratovObjects/Objects/ObjectFromJson.h"
#include "ElistratovObjects/Objects/ObjectFromJsonModel.h"

// Sets default values for this component's properties
UObjectsHandler::UObjectsHandler()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	ProjectPath = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir());
	JSONPath = ProjectPath + "Content/objects.json";
	
	JsonStructIO = CreateDefaultSubobject<UJsonStructReadWriter>("JsonStructIO");
}


// Called when the game starts
void UObjectsHandler::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UObjectsHandler::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

/** Create structure from JSON, spawn objects and initialize models */
void UObjectsHandler::SpawnObjectsFromJson()
{
	bool bOutSuccess = false;
	
	FJsonObjects JsonObjects = JsonStructIO->ReadObjectsStructFromJsonFile(JSONPath, bOutSuccess);

	for (int i = 0; i < JsonObjects.objects.Num(); i++)
	{
		FJsonObjectInfo NewObjectInfo = JsonObjects.objects[i];
		
		FVector Location;
		Location.X = NewObjectInfo.position[0];
		Location.Y = NewObjectInfo.position[1];
		Location.Z = NewObjectInfo.position[2];

		FActorSpawnParameters SpawnParameters;
		SpawnParameters.Owner = GetOwner();
		SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		AObjectFromJson* NewObject = GetWorld()->SpawnActor<AObjectFromJson>(
			AObjectFromJson::StaticClass(),
			Location,
			FRotator(0),
			SpawnParameters);
		NewObject->LoadObjectState(NewObjectInfo.id, NewObjectInfo.name, NewObjectInfo.color, NewObjectInfo.isActive);

		ObjectsArray.Add(NewObject);
	}
}

/** Create JSON by structures model data */
void UObjectsHandler::CreateJsonFromObjects(bool& bOutSuccess)
{
	if(ObjectsArray.IsEmpty())
	{
		return;
	}

	bOutSuccess = false;
	FJsonObjects NewJsonObjects;
	
	for(int i = 0; i < ObjectsArray.Num(); i++)
	{
		NewJsonObjects.objects.Add(IJsonObjectModelInterface::Execute_GetObjectInfo(ObjectsArray[i]->GetComponentByClass(UObjectFromJsonModel::StaticClass())));
	}

	JsonStructIO->WriteObjectsStructToJsonFile(JSONPath, NewJsonObjects, bOutSuccess);

	if (!bOutSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("Json object creation failed! Fix problem before trying again."));

		return;
	}
	
	bOutSuccess = true;
}

TArray<AObjectFromJson*> UObjectsHandler::GetObjectsArray() const
{
	return ObjectsArray;
}

// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectFromJsonModel.h"

// Sets default values for this component's properties
UObjectFromJsonModel::UObjectFromJsonModel()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;	//Disable tick for model, because it is object for data handles
}

// Called when the game starts
void UObjectFromJsonModel::BeginPlay()
{
	Super::BeginPlay();
}

bool UObjectFromJsonModel::IsInitialized() const
{
	if(!bIsInitialized)
	{
		UE_LOG(LogTemp, Error, TEXT("Model is not initialized! Call SetObjectInfo function."));
	}
	
	return bIsInitialized;
}

FJsonObjectInfo UObjectFromJsonModel::GetObjectInfo_Implementation()
{
	if(!IsInitialized())
	{
		return FJsonObjectInfo();
	}
		
	return ObjectInfo;
}

void UObjectFromJsonModel::GetUIObjectInfo(int& ID, FColor& Color, bool& bIsObjectActive)
{
	if(!IsInitialized())
	{
		ID = 0;
		Color = FColor::White;
		bIsObjectActive = false;
	}
	
	ID = ObjectInfo.id;
	Color = GetCurrentFColor();
	bIsObjectActive = ObjectInfo.isActive;
}

FColor UObjectFromJsonModel::GetCurrentFColor() const
{
	if(!IsInitialized())
	{
		return FColor::White;
	}
	
	return Colors.FindRef(ObjectInfo.color);
}

TMap<FString, FColor> UObjectFromJsonModel::GetColors() const
{
	if(!IsInitialized())
	{
		return TMap<FString, FColor>();
	}
	
	return Colors;
}

void UObjectFromJsonModel::SetIsInitialized(const bool bNewInitialized)
{
	this->bIsInitialized = bNewInitialized;
}


void UObjectFromJsonModel::SetObjectInfo(const FJsonObjectInfo& NewObjectInfo)
{
	this->ObjectInfo = NewObjectInfo;
}

void UObjectFromJsonModel::SetObjectInfo(const int NewID, FString NewName, const TArray<float>& NewPosition,
	FString NewColor, const bool bNewActive)
{
	ObjectInfo.id = NewID;
	ObjectInfo.name = NewName;
	ObjectInfo.position = NewPosition;
	ObjectInfo.color = NewColor;
	ObjectInfo.isActive = bNewActive;
}

// Toggle isActive and random new color 
void UObjectFromJsonModel::UpdateObjectInfo()
{

	if(!bIsInitialized)
	{
		UE_LOG(LogTemp, Error, TEXT("Trying Update model before initialized! Call SetObjectInfo function."));
		return;
	}

	// Random new color
	TMap<FString, FColor> NewColors = Colors;
	TArray<FString> NewColorsArray;
	NewColors.Remove(ObjectInfo.color);
	NewColors.GenerateKeyArray(NewColorsArray);

	FString NewColor = NewColorsArray[FMath::RandRange(0, NewColorsArray.Num() - 1)];

	// Change model states
	ObjectInfo.color = NewColor;
	ObjectInfo.isActive = !ObjectInfo.isActive;

#if WITH_EDITOR
	GEngine->AddOnScreenDebugMessage(0, 10, FColor::Blue,
		FString::Printf(TEXT("New object state: '%i', '%s'"),
			ObjectInfo.isActive,
			*NewColor));
#endif

	// Pull delegate to message views about model changing
	OnStateChange.Broadcast(Colors.FindRef(NewColor), ObjectInfo.isActive);

	UE_LOG(LogTemp, Log, TEXT("Model updated."));
}

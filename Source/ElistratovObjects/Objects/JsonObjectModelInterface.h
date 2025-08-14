// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StructsObjectFromJson.h"
#include "UObject/Interface.h"
#include "JsonObjectModelInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UJsonObjectModelInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ELISTRATOVOBJECTS_API IJsonObjectModelInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	// Called when needs full object model
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	FJsonObjectInfo GetObjectInfo();
};

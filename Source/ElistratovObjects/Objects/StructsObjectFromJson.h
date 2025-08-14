// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StructsObjectFromJson.generated.h"

USTRUCT(BlueprintType)
struct FJsonObjectInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int id = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString name = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<float> position;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString color = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool isActive = false;
};

USTRUCT(BlueprintType)
struct FJsonObjects
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FJsonObjectInfo> objects;
};

/**
 * 
 */
UCLASS()
class ELISTRATOVOBJECTS_API UStructsObjectFromJson: public UObject
{
	GENERATED_BODY()
};

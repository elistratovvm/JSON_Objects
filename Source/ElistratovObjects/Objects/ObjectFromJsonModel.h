// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "JsonObjectModelInterface.h"
#include "StructsObjectFromJson.h"
#include "Components/ActorComponent.h"
#include "ObjectFromJsonModel.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStateChange, FColor, CurrentColor, bool, bCurrentActive);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ELISTRATOVOBJECTS_API UObjectFromJsonModel : public UActorComponent, public IJsonObjectModelInterface
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UObjectFromJsonModel();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	/** Boolean for check model initialization */
	bool bIsInitialized = false;

	/** Model */ 
	FJsonObjectInfo ObjectInfo;

	TMap<FString, FColor> Colors = {
		{ "red",	FColor::Red },
		{ "blue",	FColor::Blue },
		{ "green",	FColor::Green },
		{ "silver",	FColor::Silver },
		{ "yellow",	FColor::Yellow }};

public:
	/** Delegate for view update */
	UPROPERTY(BlueprintAssignable)
	FOnStateChange OnStateChange;

	/** Check JsonObjectModelInterface.h */
	UFUNCTION(BlueprintCallable)
	virtual FJsonObjectInfo GetObjectInfo_Implementation() override;
	
	UFUNCTION(BlueprintCallable)
	[[nodiscard]] TMap<FString, FColor> GetColors() const;

	/** Model information for initialize UI view */
	UFUNCTION(BlueprintCallable, BlueprintPure)
	void GetUIObjectInfo(int& ID, FColor& Color, bool& bIsObjectActive);
	
	[[nodiscard]] bool IsInitialized() const;

	/** Called for get FColor instead of FString */
	[[nodiscard]] FColor GetCurrentFColor() const;
	
	void SetIsInitialized(bool bNewInitialized);
	void SetObjectInfo(const FJsonObjectInfo& NewObjectInfo);
	void SetObjectInfo(int NewID, FString NewName, const TArray<float>& NewPosition, FString NewColor, bool bNewActive);

	/** Called when player interact with object */
	void UpdateObjectInfo();
};

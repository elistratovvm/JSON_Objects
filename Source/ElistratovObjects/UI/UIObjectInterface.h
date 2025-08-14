// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "UIObjectInterface.generated.h"

class UObjectFromJsonModel;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UUIObjectInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ELISTRATOVOBJECTS_API IUIObjectInterface
{
	GENERATED_BODY()

	
public:
	/** Called when model data is initially displayed in UI.
	 *
	 * @param NewObjectModel	Component containing the model.
	 * @param NewID				Object ID.
	 * @param NewColor			Object color.
	 * @param bNewActive		Object activity.
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void SetUIInformation(UObjectFromJsonModel* NewObjectModel, int NewID, FColor NewColor, bool bNewActive);
};

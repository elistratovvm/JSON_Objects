// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "JsonObjectInterface.h"
#include "StructsObjectFromJson.h"
#include "GameFramework/Actor.h"
#include "Blueprint/UserWidget.h"
#include "ObjectFromJson.generated.h"

class UObjectFromJsonModel;

UCLASS()
class ELISTRATOVOBJECTS_API AObjectFromJson : public AActor, public IJsonObjectInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AObjectFromJson();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	/** Object mesh - cube or sphere */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* ObjectMesh = nullptr;

	/** Model for MVC architecture. Contains all state and change model logic */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UObjectFromJsonModel* ObjectModel = nullptr;

	/** Call for initialize object model */
	UFUNCTION(BlueprintCallable)
	void LoadObjectState(int NewID, FString NewName, FString NewColor, bool bNewIsActive);

	/** Call when player interact with object */
	UFUNCTION(BlueprintCallable)
	virtual void ActionObject_Implementation() override;

private:
	UPROPERTY(EditAnywhere)
	UStaticMesh* BoxMesh;

	UPROPERTY(EditAnywhere)
	UStaticMesh* SphereMesh;

	UPROPERTY(EditAnywhere)
	UMaterial* MeshMaterial;

	/** Dynamic material instance for change object color */
	UPROPERTY(EditAnywhere)
	UMaterialInstanceDynamic* MeshInstance = nullptr;

	/** Select box or sphere shape */
	void SetShapeByName();

	/** Called to initialize object color by JSON data */
	void SetShapeColor() const;

	/** Delegate function. Called when model changed.
	 *
	 * @param CurrentColor		Paints shape in this color
	 * @param bCurrentActive	Does not used in this function
	 */
	UFUNCTION()
	void SetShapeNewColor(FColor CurrentColor, bool bCurrentActive);
};

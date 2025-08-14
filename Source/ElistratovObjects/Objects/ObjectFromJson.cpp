// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectFromJson.h"
#include "ObjectFromJsonModel.h"
#include "StructsObjectFromJson.h"

// Sets default values
AObjectFromJson::AObjectFromJson()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create model component
	ObjectModel = CreateDefaultSubobject<UObjectFromJsonModel>("Model");

	//Going to basic shapes and material
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	static ConstructorHelpers::FObjectFinder<UMaterial> Mesh(TEXT("/Script/Engine.Material'/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial'"));

	BoxMesh = Box.Object;
	SphereMesh = Sphere.Object;
	MeshMaterial = Mesh.Object;
	
	ObjectMesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	MeshInstance = ObjectMesh->CreateDynamicMaterialInstance(0, MeshMaterial);
	RootComponent = ObjectMesh;
}

// Called when the game starts or when spawned
void AObjectFromJson::BeginPlay()
{
	Super::BeginPlay();

	ObjectModel->OnStateChange.AddDynamic(this, &AObjectFromJson::SetShapeNewColor);
}

// Called every frame
void AObjectFromJson::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called after object spawn. Initialize model and world view
void AObjectFromJson::LoadObjectState(int NewID, FString NewName, FString NewColor, bool bNewIsActive)
{
	ObjectModel->SetIsInitialized(true);

	TArray<float> PositionArray;
	PositionArray.Add(this->GetActorLocation().X);
	PositionArray.Add(this->GetActorLocation().Y);
	PositionArray.Add(this->GetActorLocation().Z);
	
	ObjectModel->SetObjectInfo(
		NewID,
		NewName,
		PositionArray,
		NewColor.ToLower(),
		bNewIsActive);

	SetShapeByName();
	SetShapeColor();
}

// Update model when player interact with object
void AObjectFromJson::ActionObject_Implementation()
{
	if (ObjectModel->IsInitialized())
	{
		ObjectModel->UpdateObjectInfo();
	}

}

// Selecting shape by first letter of its name
void AObjectFromJson::SetShapeByName()
{
	switch (IJsonObjectModelInterface::Execute_GetObjectInfo(ObjectModel).name[0])
	{
	case ('B'):
	case ('b'):
		{
			ObjectMesh->SetStaticMesh(BoxMesh);
			break;
		}
	case ('S'):
	case ('s'):
		{
			ObjectMesh->SetStaticMesh(SphereMesh);
			break;
		}
	default:
		{
			UE_LOG(LogTemp, Warning, TEXT("Unexpected value of Name. Create Box shape."));
			ObjectMesh->SetStaticMesh(BoxMesh);
		}
	}
}

// Initialize shape color
void AObjectFromJson::SetShapeColor() const
{
	if (!ObjectModel->GetColors().Contains(IJsonObjectModelInterface::Execute_GetObjectInfo(ObjectModel).color))
	{
		UE_LOG(LogTemp, Warning, TEXT("Unexpected value of Color. Color will be set to white."));
		MeshInstance->SetVectorParameterValue("Color", FColor::White);
	}

	MeshInstance->SetVectorParameterValue(
		"Color",
		ObjectModel->GetCurrentFColor());
}

// Called when model update for update world view
void AObjectFromJson::SetShapeNewColor(FColor CurrentColor, bool bCurrentActive)
{
	MeshInstance->SetVectorParameterValue("Color", CurrentColor);
}

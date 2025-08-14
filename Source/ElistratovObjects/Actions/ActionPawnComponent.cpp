// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionPawnComponent.h"
#include "ElistratovObjects/Objects/JsonObjectInterface.h"

// Sets default values for this component's properties
UActionPawnComponent::UActionPawnComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UActionPawnComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UActionPawnComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	TraceToGetInteractObject();
}

// Trying to interact with object to change its state
void UActionPawnComponent::ActionPawn()
{
	if (!(InteractObject && InteractObject != nullptr))
	{
		UE_LOG(LogTemp, Log, TEXT("Trying to interact with no actor or non-interactable actor."));

		return;
	}
	
	if (!InteractObject->Implements<UJsonObjectInterface>())
	{
		UE_LOG(LogTemp, Log, TEXT("Trying to interact with non-interactable actor."));

		return;
	}
	
	IJsonObjectInterface::Execute_ActionObject(InteractObject);
}

// Trace for update InteractObject
void UActionPawnComponent::TraceToGetInteractObject()
{
	// Create trace parameters
	FCollisionQueryParams TraceParams = FCollisionQueryParams(FName(TEXT("Trace")), true, GetOwner());
	TraceParams.bTraceComplex = true;
	TraceParams.bReturnPhysicalMaterial = false;
	
	FHitResult RV_Hit(ForceInit);
	// Coordinates for trace vector
	const FVector StartHitLocation = GetOwner()->GetActorLocation();
	const FVector EndHitLocation = StartHitLocation + GetOwner()->GetActorForwardVector() * TraceLength;
	
	GetWorld()->LineTraceSingleByChannel(
		RV_Hit,
		StartHitLocation,
		EndHitLocation,
		ECC_WorldDynamic,
		TraceParams);

#if WITH_EDITOR
	DrawDebugLine(GetWorld(),
		StartHitLocation,
		EndHitLocation,
		FColor::Red);
#endif

	InteractObject = RV_Hit.GetActor();
}


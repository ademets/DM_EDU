// Copyright Alex Demets

#include "AnimationBaseComponent.h"


// Sets default values for this component's properties
UAnimationBaseComponent::UAnimationBaseComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	//FrameRate = 10;
}


// Called when the game starts
void UAnimationBaseComponent::BeginPlay()
{
	Super::BeginPlay();

	Setup();
	
}


// Called every frame
void UAnimationBaseComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
	Super::TickComponent( DeltaTime, TickType, ThisTickFunction );

	// ...
}

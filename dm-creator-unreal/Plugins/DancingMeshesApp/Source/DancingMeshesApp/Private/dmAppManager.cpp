// Copyright Alexander Demets


#include "dmAppManager.h"

// Sets default values for this component's properties
UdmAppManager::UdmAppManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UdmAppManager::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UdmAppManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


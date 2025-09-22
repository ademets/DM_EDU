// Copyright Alex Demets

#include "ManipulatorGizmo.h"


// Sets default values
AManipulatorGizmo::AManipulatorGizmo()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GizmoMode = EGizmoMode::GM_UniversalGizmo;

}

// Called when the game starts or when spawned
void AManipulatorGizmo::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AManipulatorGizmo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


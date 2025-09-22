// Copyright Alex Demets

#include "SelectorComponent.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values for this component's properties
USelectorComponent::USelectorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...

	TraceType = ESelectorTraceType::STT_Combined;
	Selection = ESelectorSelectionMode::SSM_SingleSelection;
	SnapMode = ESelectorSnapMode::SSM_Smart;
}


// Called when the game starts
void USelectorComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void USelectorComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void USelectorComponent::Setup( ESelectorTraceType Type, ESelectorSelectionMode Mode, ESelectorSnapMode SnapTo )
{
	this->TraceType = Type;
	this->Selection = Mode;
	this->SnapMode = SnapTo;
}

bool USelectorComponent::TraceSelection( ESelectorTraceType _TraceType, TArray<FHitResult> &_Hits )
{
	return false;
}

bool USelectorComponent::SnapToSelection( float Length, float Radius, FVector &OutSnappedPosition )
{

	FVector StartLocation = this->GetComponentLocation();
	FVector EndLocation = StartLocation + this->GetForwardVector() * Length;
	//FVector StartLocation = Start;
	//FVector EndLocation = Start + Direction.Normalize() * Length;
	float SphereRadius = Radius;

	TArray <FHitResult> OutHits;
	FVector ImpactPoint;
	FVector ImpactNormal;
	TWeakObjectPtr<UPrimitiveComponent> HitComponent;

	// general check for any hit along streched sphere
	UKismetSystemLibrary::SphereTraceMulti((UObject*)this->GetWorld(), StartLocation, EndLocation, SphereRadius, UEngineTypes::ConvertToTraceType(ECC_SnapTraceChannel), true, TArray<AActor *>({}), EDrawDebugTrace::ForOneFrame, OutHits, true);

	if ( OutHits.Num() > 0 ) {

		HitComponent = OutHits[0].Component;
		ImpactPoint = OutHits[0].ImpactPoint;
		ImpactNormal = OutHits[0].ImpactNormal;

		// check for snapmodes, around sphere of ImpactPoint, with SphereRadius:
		// - check smartsnap
		// - check grid
		// - check sockets
		// - check surface
		// - check origin
		// snap to point, with highest priority (top-down)

		OutSnappedPosition = ImpactPoint;
		//UKismetSystemLibrary::SphereTraceMulti(this->GetWorld(), StartLocation, EndLocation, SphereRadius, UEngineTypes::ConvertToTraceType(ECC_SnapTraceChannel), true, TArray<AActor *>({}), EDrawDebugTrace::ForOneFrame, OutHits, true);
		return true;

	}

	OutSnappedPosition = StartLocation;

	return false;
}




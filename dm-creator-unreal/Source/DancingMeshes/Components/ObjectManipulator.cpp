// Copyright Alex Demets

#include "ObjectManipulator.h"

#include "Engine/Engine.h" 
#include "Runtime/Engine/Public/CollisionQueryParams.h"
#include "Runtime/Engine/Classes/Engine/World.h"

#include "Kismet/KismetSystemLibrary.h"

//#include "DancingMeshesFunctionLibrary.h"

///////////////////////////////////////////////////////////////////////////////
//
// UManipulatable Implementation
// returns true if Manipulator is first, false if there is already somebody grabbing the Component
//

UManipulatable::UManipulatable()
{
	LockTransform = ETransformMode2::TM_FullTransform;
	LockAxis = ELockAxis2::LA_None;
	LockScale = EScaleType::TM_Freescale;
}

bool UManipulatable::RegisterManipulator(const UObjectManipulator *Manipulator)
{
	IsGrabbed = true;

	//Manipulators.Add(Manipulator);	//uncommented 4.25

	bool isFirst = false;
	GrabbedComponents.Add(Manipulator->GetManipulatedComponent(), &isFirst);
	isFirst = !isFirst;

	isFirst = !Manipulated.Contains(Manipulator->GetManipulatedComponent());
	//
	TSet<const class UObjectManipulator *> &manips = Manipulated.FindOrAdd(Manipulator->GetManipulatedComponent());
	manips.Add(Manipulator);


	if (Manipulator->GrabMode == EGrabMode::GM_Actor) {
		IsActorGrabbed = true;
		if (OnActorGrabbed.IsBound()) {
			OnActorGrabbed.Broadcast(Manipulator);
		}
			
		if (OnComponentGrabbed.IsBound()) {
			OnComponentGrabbed.Broadcast(Manipulator, Manipulator->GetManipulatedComponent());
		}
			
	}
	else {
		if (OnComponentGrabbed.IsBound()) {
			OnComponentGrabbed.Broadcast(Manipulator, Manipulator->GetManipulatedComponent());
		}
			
	}

	return isFirst;
}

void UManipulatable::ReleaseManipulator(const UObjectManipulator *Manipulator)
{
	//Manipulators.Remove(Manipulator);	//uncommented 4.25
	GrabbedComponents.Remove(Manipulator->GetManipulatedComponent());


	TSet<const class UObjectManipulator *> *manips = Manipulated.Find(Manipulator->GetManipulatedComponent());
	if (manips != nullptr) {
		manips->Remove(Manipulator);
		//manips->Remove(Manipulator);

		if (manips->Num() <= 0) {
			Manipulated.Remove(Manipulator->GetManipulatedComponent());
		}
	}
	

	if (Manipulator->GrabMode == EGrabMode::GM_Actor) {
		if (OnActorReleased.IsBound()) {
			OnActorReleased.Broadcast(Manipulator);
		}
		if (OnComponentReleased.IsBound()) {
			OnComponentReleased.Broadcast(Manipulator, Manipulator->GetManipulatedComponent());
		}
	}
	else {
		if (OnComponentReleased.IsBound()) {
			OnComponentReleased.Broadcast(Manipulator, Manipulator->GetManipulatedComponent());
		}
	}

	IsActorGrabbed = false;
	for (TWeakObjectPtr<UObjectManipulator> manip : Manipulators) {
		if (manip->GrabMode == EGrabMode::GM_Actor) {
			IsActorGrabbed = true;
		}
	}
	if (Manipulators.Num() <= 0) {
		IsGrabbed = false;
	}
}

bool UManipulatable::IsGrabbedAt(const USceneComponent *SceneComponent) const
{
	return Manipulated.Contains(SceneComponent);
}

const UObjectManipulator * UManipulatable::IsGrabbedAtBy(const USceneComponent *SceneComponent) const
{

	return Manipulated.Find(SceneComponent)->Array()[0];
}

//
///////////////////////////////////////////////////////////////////////////////////////////////////
//
// UObjectManipulator Implementation
//
///////////////////////////////////////////////////////////////////////////////////////////////////
//

// Sets default values for this component's properties
UObjectManipulator::UObjectManipulator()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	GrabMode = EGrabMode::GM_Actor;
	ManipulationMode = EManipulationMode::MM_Hook;
	LockTransform = ETransformMode2::TM_FullTransform;
	LockAxis = ELockAxis2::LA_None;
	LockScale = EScaleType::TM_Uniform;

	RayLength = 1000;
	ScaleScale = 0.02f;

	DebugDraw = true;

	IsGrabbing = false;
	IsTwoPointMode = false;
	IsFirstManipulator = true;

}


// Called when the game starts
void UObjectManipulator::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


void UObjectManipulator::TransformOnStick()
{
	if (IsFirstManipulator) {
		if ((LockTransform == ETransformMode2::TM_FullTransform) || (LockTransform == ETransformMode2::TM_Position)) {
			FVector Target = this->GetComponentLocation() + (this->GetForwardVector() * ManipulatorToImpactDistance) + ObjectToImpactOffset;
			SetTargetLocation(Target, ESnapMode::SM_None);
		}

		if (OtherManipulator != nullptr) {
			
			FVector CurrentDeltaAttack = OtherManipulator->PointOfAttack() - this->PointOfAttack();
			FQuat targetRotation = FQuat::FindBetween(DeltaAttackPoint, CurrentDeltaAttack);
			AddTargetRotation(targetRotation.Rotator(), ESnapMode::SM_None);

		}
	}
}

void UObjectManipulator::TransformHooked()
{
	if (IsFirstManipulator) {
		if ((LockTransform == ETransformMode2::TM_FullTransform) || (LockTransform == ETransformMode2::TM_Rotation)) {

			FTransform Target;
			Target = LocalManipulatorToPuppetDelta * this->GetComponentTransform();

			SetTargetRotation(Target.GetRotation().Rotator(), ESnapMode::SM_None);
		}

		if ((LockTransform == ETransformMode2::TM_FullTransform) || (LockTransform == ETransformMode2::TM_Position)) {

			FVector T1 = this->GetComponentLocation();
			FVector T2 = this->GetForwardVector() * ManipulatorToImpactDistance;
			FVector T3 = this->GetComponentTransform().TransformVector(LocalManipulatorToPuppetOffset);
			FVector Target = T1 + T2 + T3;

			SetTargetLocation(Target, ESnapMode::SM_None);

			if (DebugDraw) {
				
				UKismetSystemLibrary::DrawDebugLine((UObject*)this->GetWorld(), this->GetComponentLocation(), this->GetComponentLocation() + LocalManipulatorToPuppetOffset, FColor::Blue);
				UKismetSystemLibrary::DrawDebugLine((UObject*)this->GetWorld(), this->GetComponentLocation(), this->GetComponentLocation() + LocalManipulatorToPuppetDelta.GetLocation(), FColor::Cyan);

				UKismetSystemLibrary::DrawDebugLine((UObject*)this->GetWorld(), T1, T1 + T2, FColor::Yellow);
				UKismetSystemLibrary::DrawDebugLine((UObject*)this->GetWorld(), T1 + T2, T1 + T2 + T3, FColor::Blue);
			}

		}
	}

}

void UObjectManipulator::TransformMirrored()
{
	if (IsFirstManipulator) {
		if ((LockTransform == ETransformMode2::TM_FullTransform) || (LockTransform == ETransformMode2::TM_Rotation)) {

			FQuat DeltaRotation = this->GetComponentQuat() - StartTransform.GetRotation();
			FQuat Target = StartObjectTransform.GetRotation() + DeltaRotation;

			SetTargetRotation(Target.Rotator(), ESnapMode::SM_None);
		}

		if ((LockTransform == ETransformMode2::TM_FullTransform) || (LockTransform == ETransformMode2::TM_Position)) {

			FVector DeltaLocation = this->GetComponentLocation() - StartTransform.GetLocation();
			FVector Target = StartObjectTransform.GetLocation() + DeltaLocation;

			SetTargetLocation(Target, ESnapMode::SM_None);
		}
	}

}

void UObjectManipulator::TransformGizmo()
{
	if (LockTransform == ETransformMode2::TM_Position) 
	{
		FVector CurrentTargetDelta = this->GetComponentLocation() + (this->GetForwardVector() * ManipulatorToImpactDistance) + ObjectToImpactOffset;
		FVector Delta = CurrentTargetDelta - GizmoTargetLocation;

		switch (LockAxis) {
		case ELockAxis2::LA_X:
			Delta = Delta.ProjectOnToNormal(ManipulatedComponent->GetForwardVector());
			break;
		case ELockAxis2::LA_Y:
			Delta = Delta.ProjectOnToNormal(ManipulatedComponent->GetRightVector());
			break;
		case ELockAxis2::LA_Z:
			Delta = Delta.ProjectOnToNormal(ManipulatedComponent->GetUpVector());
			break;
		}
		AddTargetLocation(Delta, ESnapMode::SM_None);

		GizmoTargetLocation = CurrentTargetDelta;
	}

	else if (LockTransform == ETransformMode2::TM_Rotation) 
	{

		// 
		FVector CurrentTargetDelta = this->PointOfAttack() - ManipulatedComponent->GetComponentLocation();
		FVector Delta = CurrentTargetDelta - GizmoTargetRotation;
		FQuat DeltaRotation = FQuat::FindBetween(GizmoTargetRotation.GetSafeNormal(), CurrentTargetDelta.GetSafeNormal());

		// convert directions from world space to local space, and calculate corresponding quat rotation
		FVector LocalTargetDelta = ManipulatedComponent->GetComponentTransform().InverseTransformVectorNoScale(CurrentTargetDelta);
		FVector LocalGizmoTargetDelta = ManipulatedComponent->GetComponentTransform().InverseTransformVectorNoScale(GizmoTargetRotation);
		FVector LocalDelta = LocalTargetDelta - LocalGizmoTargetDelta;
		FQuat LocalDeltaRotation = FQuat::FindBetween(LocalGizmoTargetDelta.GetSafeNormal(), LocalTargetDelta.GetSafeNormal());
		
		FRotator LocalDeltaRotator = LocalDeltaRotation.Rotator();

		switch (LockAxis) {
		case ELockAxis2::LA_X:
			LocalDeltaRotator.Pitch = 0;
			LocalDeltaRotator.Yaw = 0;
			break;
		case ELockAxis2::LA_Y:
			LocalDeltaRotator.Roll = 0;
			LocalDeltaRotator.Yaw = 0;
			break;
		case ELockAxis2::LA_Z:
			LocalDeltaRotator.Pitch = 0;
			LocalDeltaRotator.Roll = 0;
			break;
		case ELockAxis2::LA_XY:
			LocalDeltaRotator.Yaw = 0;
			break;

		}
		LocalDeltaRotation = LocalDeltaRotator.Quaternion();

		//AddTargetQuat(DeltaRotation, ESnapMode::SM_None);
		AddTargetQuatLocal(LocalDeltaRotation, ESnapMode::SM_None);

		if (DebugDraw) {
			UKismetSystemLibrary::DrawDebugLine((UObject*)this->GetWorld(), ManipulatedComponent->GetComponentLocation(), ManipulatedComponent->GetComponentLocation() + CurrentTargetDelta, FColor::Blue);
			UKismetSystemLibrary::DrawDebugLine((UObject*)this->GetWorld(), ManipulatedComponent->GetComponentLocation(), ManipulatedComponent->GetComponentLocation() + GizmoTargetRotation, FColor::Yellow);
			UKismetSystemLibrary::DrawDebugLine((UObject*)this->GetWorld(), ManipulatedComponent->GetComponentLocation(), this->PointOfAttack(), FColor::Red);
		}

		GizmoTargetRotation = CurrentTargetDelta;

	}

	else if (LockTransform == ETransformMode2::TM_Scale) 
	{

		FVector CurrentTargetDelta = this->GetComponentLocation() + (this->GetForwardVector() * ManipulatorToImpactDistance) + ObjectToImpactOffset;
		FVector Delta = CurrentTargetDelta - GizmoTargetScale;
		float length;
		float sign;
		//float distanceSign;

		switch (LockAxis) {
		case ELockAxis2::LA_X:
		{
			Delta = Delta.ProjectOnToNormal(ManipulatedComponent->GetForwardVector());
			sign = FMath::Sign(FVector::DotProduct(Delta, ManipulatedComponent->GetForwardVector()));
			length = Delta.Size() * 0.01f * sign;
			Delta = FVector(length, 0, 0);
		} break;
		case ELockAxis2::LA_Y:
		{
			Delta = Delta.ProjectOnToNormal(ManipulatedComponent->GetRightVector());
			sign = FMath::Sign(FVector::DotProduct(Delta, ManipulatedComponent->GetRightVector()));
			length = Delta.Size() * 0.01f * sign;
			Delta = FVector(0, length, 0);
		} break;
		case ELockAxis2::LA_Z:
		{
			Delta = Delta.ProjectOnToNormal(ManipulatedComponent->GetUpVector());
			sign = FMath::Sign(FVector::DotProduct(Delta, ManipulatedComponent->GetUpVector()));
			length = Delta.Size() * 0.01f * sign;
			Delta = FVector(0, 0, length);
		} break;
		}
		//FString deltaValue = FString("DeltaScale: ");
		//deltaValue += Delta.ToString();
		//	if (GEngine)
		//		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, deltaValue);
		FVector currentScale = ManipulatedComponent->GetComponentScale();
		SetTargetScale(currentScale + Delta, ESnapMode::SM_None);

		GizmoTargetScale = CurrentTargetDelta;
	}
}

void UObjectManipulator::SetTargetLocation(FVector TargetLocation, ESnapMode Snap)
{
	FVector Target;
	bool IsColliding = SnapToPosition(TargetLocation, Snap, Target);
	if (IsColliding)
		ManipulatedComponent->SetWorldLocation(Target);
	else
		ManipulatedComponent->SetWorldLocation(TargetLocation);
}

void UObjectManipulator::SetTargetRotation(FRotator TargetRotation, ESnapMode Snap)
{
	ManipulatedComponent->SetWorldRotation(TargetRotation);
}


void UObjectManipulator::SetTargetScale(FVector TargetScale, ESnapMode Snap)
{
//	if (GEngine)
//		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Called SetTargetScale."));
	ManipulatedComponent->SetWorldScale3D(TargetScale);
}

void UObjectManipulator::AddTargetRotation(FRotator TargetRotation, ESnapMode Snap)
{
	ManipulatedComponent->AddWorldRotation(TargetRotation);
}

void UObjectManipulator::AddTargetQuat(FQuat TargetRotation, ESnapMode Snap)
{
	ManipulatedComponent->AddWorldRotation(TargetRotation);
}

void UObjectManipulator::AddTargetQuatLocal(FQuat TargetRotation, ESnapMode Snap)
{
	//ManipulatedComponent->AddRelativeRotation(TargetRotation);
	ManipulatedComponent->AddLocalRotation(TargetRotation);
}

void UObjectManipulator::AddTargetLocation(FVector TargetLocation, ESnapMode Snap)
{
	ManipulatedComponent->AddWorldOffset(TargetLocation);
}

FVector UObjectManipulator::CalculateScale()
{
	FVector currentDeltaAttackPoint = OtherManipulator->PointOfAttack() - this->PointOfAttack();

	//[todo][alex]: maybe make this an enum and configurable - so can switch between.
	bool percentageScale = false;	// prefer absolut scale
	
	// scale by percentage, instead of real movement - better for finetuned scales
	if (percentageScale) {
		
		float lengthDelta = currentDeltaAttackPoint.Size() - DeltaAttackPoint.Size();
		lengthDelta *= ScaleScale;
		FVector puppetScale = ManipulatedComponent->GetComponentScale();
		puppetScale = puppetScale + (puppetScale * lengthDelta);

		this->DeltaScale = lengthDelta;

		return puppetScale;
	}
	// scale absolut - so point of attacks will always stay same relative to the pivot point of manipulated object
	else {

		float percentDelta = currentDeltaAttackPoint.Size() / StartDeltaAttackPoint.Size();
		// rounding to 3 places:
		//float roundedPercent = FMath::CeilToInt(percentDelta * 1000.0f) / 1000.0f;
		//percentDelta = roundedPercent;

		FVector puppetScale = ManipulatedComponent->GetComponentScale();
		puppetScale = StartMultipointScale * percentDelta;

		this->DeltaScale = percentDelta;

		return puppetScale;
	}
}


void UObjectManipulator::UpdateOnTwoPointManipulation()
{
	float deltaScale = DeltaScale;
	if (IsFirstManipulator) {
		deltaScale = OtherManipulator->DeltaScale;
	}

 	LocalManipulatorToPuppetOffset = StartLocalManipulatorToPuppetOffset * deltaScale;
 	ObjectToImpactOffset = StartObjectToImpactOffset * deltaScale;

	FTransform localTransform = this->GetComponentTransform();
	FTransform parentTransform = ManipulatedComponent->GetComponentTransform();
	localTransform.SetToRelativeTransform(parentTransform);
	LocalManipulatorToPuppetDelta = localTransform.Inverse();

	//[todo/ademets]: not sure if necessary...
	//LocalManipulatorToPuppetOffset = this->GetComponentTransform().InverseTransformVectorNoScale(ManipulatedComponent->GetComponentLocation() - this->PointOfAttack());

	FVector CurrentDeltaAttack = OtherManipulator->PointOfAttack() - this->PointOfAttack();
	FQuat targetRotation = FQuat::FindBetween(DeltaAttackPoint, CurrentDeltaAttack);

	ObjectToImpactOffset = targetRotation.RotateVector(ObjectToImpactOffset);
	StartObjectToImpactOffset = targetRotation.RotateVector(StartObjectToImpactOffset);

	DeltaAttackPoint = CurrentDeltaAttack;
}

void UObjectManipulator::RegisterObject(FTransform ObjectTransform, FVector ImpactPoint)
{
	StartObjectTransform = ObjectTransform;
	StartImpactLocation = ImpactPoint;

	StartTransform = this->GetComponentTransform();
	StartObjectToImpactOffset = ObjectToImpactOffset = StartObjectTransform.GetLocation() - StartImpactLocation;

	FVector objectDelta = StartTransform.GetLocation() - StartImpactLocation;
	ManipulatorToImpactDistance = objectDelta.Size();

	LocalManipulatorToPuppetDelta = StartTransform.GetRelativeTransform(StartObjectTransform).Inverse();
	StartLocalManipulatorToPuppetOffset = LocalManipulatorToPuppetOffset = this->GetComponentTransform().InverseTransformVector(ManipulatedComponent->GetComponentLocation() - ImpactPoint);

	
	// GIZMO Helper
	GizmoTargetLocation = this->PointOfAttack() + ObjectToImpactOffset;
	GizmoTargetRotation = this->PointOfAttack() - ManipulatedComponent->GetComponentLocation();
	GizmoTargetScale    = this->PointOfAttack() + ObjectToImpactOffset;

	UManipulatable *manipulateableComponent = ManipulatedActor->FindComponentByClass<UManipulatable>();
	if ( (manipulateableComponent != nullptr) && (ManipulationMode != EManipulationMode::MM_Gizmo) ) {

		IsFirstManipulator = manipulateableComponent->RegisterManipulator(this);
		IsTwoPointMode = !IsFirstManipulator;

		if (IsTwoPointMode) {
			const class UObjectManipulator * other;
			other = manipulateableComponent->IsGrabbedAtBy(ManipulatedComponent.Get());
			//OtherManipulator = other;
			// for 2 point scale
			//FVector deltaAtkPoint = other->PointOfAttack() - this->PointOfAttack();
			//StartDeltaLength = deltaAtkPoint.Size();

			GrabbedObjectGrabbedBy(other, ManipulatedComponent.Get());

		}

		manipulateableComponent->OnComponentGrabbed.AddDynamic(this, &UObjectManipulator::GrabbedObjectGrabbedBy);
		manipulateableComponent->OnComponentReleased.AddDynamic(this, &UObjectManipulator::GrabbedObjectReleasedBy);
	
		//LockTransform = manipulateableComponent->LockTransform;
		//LockAxis = manipulateableComponent->LockAxis;
		//LockScale = manipulateableComponent->LockScale;

	}
}

// Called every frame
void UObjectManipulator::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (IsGrabbing && (ManipulatedActor->IsValidLowLevelFast())) {

		switch (ManipulationMode) {
		case EManipulationMode::MM_Hook:
			TransformHooked();
			break;
		case EManipulationMode::MM_Stick:
			TransformOnStick();
			break;
		case EManipulationMode::MM_Mirror:
			TransformMirrored();
			break;
		case EManipulationMode::MM_Gizmo:
			TransformGizmo();
			break;
		default:
			break;
		}

		if (IsTwoPointMode) {
			if (!IsFirstManipulator) {
				SetTargetScale(CalculateScale(), ESnapMode::SM_None);

			}
			//CalculateScale(delta);
			UpdateOnTwoPointManipulation();
		}
	}
}

bool UObjectManipulator::SnapToPosition(FVector CurrentPosition, ESnapMode SnappingMode, FVector &OutSnappedPosition)
{

	float SnapRadius = ManipulatedComponent->GetComponentScale().GetMax() * 10.0f;
	FVector Target;
	FVector ImpactNormal;
	TArray <FHitResult> OutHits;
	TWeakObjectPtr<UPrimitiveComponent> HitComponent;
	
	UKismetSystemLibrary::SphereTraceMulti((UObject*)this->GetWorld(), CurrentPosition, CurrentPosition + ManipulatedComponent->GetUpVector() * -2.0f * SnapRadius, SnapRadius, UEngineTypes::ConvertToTraceType(ECC_SnapTraceChannel), true, TArray<AActor *>({ }), EDrawDebugTrace::ForOneFrame, OutHits, true);

	if (OutHits.Num() > 0) {
		//UKismetSystemLibrary::PrintString(this->GetWorld(), L"Outhits successful. there is something here");
		HitComponent = OutHits[0].Component;
		Target = OutHits[0].ImpactPoint;
		ImpactNormal = OutHits[0].ImpactNormal;
		ImpactNormal = -ImpactNormal;
		FHitResult LineHit;
		//bool IsLineHit = UKismetSystemLibrary::LineTraceSingle(this->GetWorld(), CurrentPosition, CurrentPosition + (ImpactNormal * 1.3f * SnapRadius), UEngineTypes::ConvertToTraceType(ECC_Camera), true, TArray<AActor *>({ this->GetManipulatedActor() }), EDrawDebugTrace::ForOneFrame, LineHit, true);
		bool IsLineHit = UKismetSystemLibrary::LineTraceSingle((UObject*)this->GetWorld(), CurrentPosition, CurrentPosition + (ImpactNormal * 1.3f * SnapRadius), UEngineTypes::ConvertToTraceType(ECC_SnapTraceChannel), true, TArray<AActor *>({ }), EDrawDebugTrace::ForOneFrame, LineHit, true);

		if (IsLineHit) {
			//UKismetSystemLibrary::PrintString(this->GetWorld(), ImpactNormal.ToString(), true, true, FLinearColor::Green);
			OutSnappedPosition = LineHit.ImpactPoint;

			if (OnSnappedToPrimitive.IsBound()) {
				if (!SnappedDoOnce) {
					SnappedDoOnce = true;
					OnSnappedToPrimitive.Broadcast(this->GetManipulatedComponent(), HitComponent.Get());
				}
			}

			return true;
		}
		else {
			SnappedDoOnce = false;
		}

	}

	SnappedDoOnce = false;
	OutSnappedPosition = CurrentPosition;
	return false;
}

bool UObjectManipulator::ShootRay(FHitResult &Out)
{
	FCollisionQueryParams params;
	params.AddIgnoredActor(this->GetAttachmentRootActor());
	//UKismetSystemLibrary::LineTraceSingle
	//UWorld::LineTrace
	this->GetWorld()->LineTraceSingleByChannel(Out, this->GetComponentLocation(), this->GetForwardVector() * RayLength, ECC_Visibility, params);

	return Out.bBlockingHit;
}

void UObjectManipulator::RegisterActor(AActor* Object, FVector ImpactPoint)
{
	if (IsGrabbing) {
		Release();
	}
	GrabMode = EGrabMode::GM_Actor;

	ManipulatedActor = Object;
	ManipulatedComponent = Object->GetRootComponent();

	RegisterObject(Object->GetActorTransform(), ImpactPoint);

	IsGrabbing = true;
}

void UObjectManipulator::RegisterActorAs(AActor* Object, FVector ImpactPoint, EManipulationMode Mode, ETransformMode2 Transforming /*= ETransformMode::TM_FullTransform*/, ELockAxis2 LockAlong /*= ELockAxis::LA_None*/)
{
	ManipulationMode = Mode;
	LockTransform = Transforming;
	LockAxis = LockAlong;
	RegisterActor(Object, ImpactPoint);
}

void UObjectManipulator::RegisterComponent(USceneComponent* Object, FVector ImpactPoint)
{
	if (IsGrabbing) {
		Release();
	}
	GrabMode = EGrabMode::GM_Component;

	ManipulatedActor = Object->GetAttachmentRootActor();
	ManipulatedComponent = Object;

	if (Object->IsValidLowLevel()) {
		RegisterObject(Object->GetComponentTransform(), ImpactPoint);
	}

	IsGrabbing = true;
}

void UObjectManipulator::RegisterComponentAs(USceneComponent* Object, FVector ImpactPoint, EManipulationMode Mode /*= EManipulationMode::MM_Stick*/, ETransformMode2 Transforming /*= ETransformMode2::TM_FullTransform*/, ELockAxis2 LockAlong /*= ELockAxis2::LA_None*/)
{
	ManipulationMode = Mode;
	LockTransform = Transforming;
	LockAxis = LockAlong;
	RegisterComponent(Object, ImpactPoint);
}

void UObjectManipulator::Release()
{
	if (!IsGrabbing)
		return;

	if (ManipulatedActor.IsValid()) {

		UManipulatable *manipulateableComponent;
		manipulateableComponent = ManipulatedActor->FindComponentByClass<UManipulatable>();

		if (manipulateableComponent->IsValidLowLevelFast()) {
			manipulateableComponent->OnComponentGrabbed.RemoveDynamic(this, &UObjectManipulator::GrabbedObjectGrabbedBy);
			manipulateableComponent->OnComponentReleased.RemoveDynamic(this, &UObjectManipulator::GrabbedObjectReleasedBy);

			manipulateableComponent->ReleaseManipulator(this);
		}
	}

	IsGrabbing = false;
	IsFirstManipulator = true;
	IsTwoPointMode = false;
	OtherManipulator = nullptr;

	LockTransform = ETransformMode2::TM_FullTransform;
	LockAxis = ELockAxis2::LA_None;
	LockScale = EScaleType::TM_Uniform;

}

void UObjectManipulator::GrabbedObjectGrabbedBy(const class UObjectManipulator *Manipulator, const USceneComponent *Component)
{

	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Grabbed Object Grabby By "));
	
	if (this->ManipulatedComponent == Manipulator->GetManipulatedComponent()) {
		OtherManipulator = Manipulator;
		if (OtherManipulator->IsValidLowLevel()) {
			DeltaAttackPoint = OtherManipulator->PointOfAttack() - this->PointOfAttack();
			StartDeltaAttackPoint = DeltaAttackPoint;
			StartMultipointScale = this->ManipulatedComponent->GetComponentTransform().GetScale3D();
		}
		IsTwoPointMode = true;
	}
}

void UObjectManipulator::GrabbedObjectReleasedBy(const class UObjectManipulator *Manipulator, const USceneComponent *Component)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Grabbed Object Released By "));
	
	if (this->ManipulatedComponent == Component) {
		OtherManipulator = nullptr;
		IsFirstManipulator = true;
		IsTwoPointMode = false;
	}
}

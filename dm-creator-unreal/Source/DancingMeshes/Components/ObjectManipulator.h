// Copyright Alex Demets

#pragma once

#include "Runtime/Engine/Classes/GameFramework/Actor.h"

#include "Components/SceneComponent.h"
#include "ObjectManipulator.generated.h"

#ifndef ECC_SnapTraceChannel
	#define ECC_SnapTraceChannel ECC_GameTraceChannel4 
#endif // !ECC_SnapTraceChannel

UENUM(BlueprintType)
enum class EGrabMode : uint8
{
	GM_Actor		UMETA(DisplayName = "ActorMode"),
	GM_Component	UMETA(DisplayName = "Component"),
};

UENUM(BlueprintType)
enum class EManipulationMode : uint8
{
	MM_Stick		UMETA(DisplayName = "Stick"),
	MM_Hook			UMETA(DisplayName = "Hook"),
	MM_Mirror		UMETA(DisplayName = "Mirror"),
	MM_Gizmo		UMETA(Displayname = "Gizmo")//,
	//MM_Spawn		UMETA(Displayname = "Spawn")
};

UENUM(BlueprintType)
enum class ETransformMode2 : uint8
{
	TM_FullTransform	UMETA(DisplayName = "Full Transform"),
	TM_Position			UMETA(DisplayName = "Position"),
	TM_Rotation			UMETA(DisplayName = "Rotation"),
	TM_Scale			UMETA(DisplayName = "Scale"),
};

UENUM(BlueprintType)
enum class EScaleType : uint8
{
	TM_Freescale	UMETA(DisplayName = "Free Scale"),
	TM_Uniform		UMETA(DisplayName = "Uniform Scale"),
	TM_Fixed		UMETA(DisplayName = "Fixed Scale"),
};

UENUM(BlueprintType)
enum class ELockAxis2 : uint8
{
	LA_None		UMETA(DisplayName = "Lock to None"),
	LA_X		UMETA(DisplayName = "Lock to X"),
	LA_Y		UMETA(DisplayName = "Lock to Y"),
	LA_Z		UMETA(DisplayName = "Lock to Z"),
	LA_XY		UMETA(DisplayName = "Lock to XY"),
	LA_XZ		UMETA(DisplayName = "Lock to XZ"),
	LA_YZ		UMETA(DisplayName = "Lock to YZ"),
};

UENUM(BlueprintType)
enum class ESnapMode : uint8
{
	SM_None			UMETA(DisplayName = "No Snap"),
	SM_RelativeGrid	UMETA(DisplayName = "Grid Snap"),
	SM_WorldGrid	UMETA(DisplayName = "World Grid"),
	SM_Smart		UMETA(DisplayName = "Smart Snap")
};

class UObjectManipulator;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FActorGrabbed, const class UObjectManipulator *, Manipulator);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FActorReleased, const class UObjectManipulator *, Manipulator);
DECLARE_DELEGATE_OneParam(FTestDelegate, bool);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FComponentGrabbed, const class UObjectManipulator *, Manipulator, const USceneComponent *, GrabbedComponent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FComponentReleased, const class UObjectManipulator *, Manipulator, const USceneComponent *, ReleasedComponent);


UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class DANCINGMESHES_API UManipulatable : public UActorComponent
{
	GENERATED_BODY()

	DECLARE_MULTICAST_DELEGATE_OneParam(FTestMulticastDelegate, bool);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTestDynamicMulticastDelegate, bool, State);

public:

	UManipulatable();

	UPROPERTY(BlueprintReadWrite)
	bool IsActorGrabbed;
	UPROPERTY(BlueprintReadWrite)
	bool IsGrabbed;
	UPROPERTY(BlueprintReadWrite)
	ETransformMode2 LockTransform;
	UPROPERTY(BlueprintReadWrite)
	EScaleType LockScale;
	UPROPERTY(BlueprintReadWrite)
	ELockAxis2 LockAxis;

protected:
	TSet<TWeakObjectPtr<class UObjectManipulator>> Manipulators;
	TSet<TWeakObjectPtr<USceneComponent>> GrabbedComponents;

	TMap<const USceneComponent *, TSet<const class UObjectManipulator *>> Manipulated;

public:

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual bool RegisterManipulator(const class UObjectManipulator *Manipulator);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void ReleaseManipulator(const UObjectManipulator *Manipulator);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DancingMeshes|Manipulator")
	virtual bool IsGrabbedAt(const USceneComponent *SceneComponent) const;
	//UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DancingMeshes|Manipulator")
	virtual const UObjectManipulator * IsGrabbedAtBy(const USceneComponent *SceneComponent) const;

	//UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DancingMeshes|Manipulator")
	//virtual class UObjectManipulator* ComponentGrabbedBy(const USceneComponent *SceneComponent) const;

	//UPROPERTY(BlueprintAssignable, Category = "DancingMeshes|Manipulator")
	FActorGrabbed OnActorGrabbed;
	UPROPERTY(BlueprintAssignable, Category = "DancingMeshes|Manipulator")
	FActorReleased OnActorReleased;
	UPROPERTY(BlueprintAssignable, Category = "DancingMeshes|Manipulator")
	FComponentGrabbed OnComponentGrabbed;
	UPROPERTY(BlueprintAssignable, Category = "DancingMeshes|Manipulator")
	FComponentReleased OnComponentReleased;

	//UPROPERTY(BlueprintAssignable, Category = "DancingMeshes|Manipulator")
	//UPROPERTY()
	FTestDelegate OnTestDelegate;
	//UPROPERTY()
	FTestMulticastDelegate OnTestMulticastDelegate;
	UPROPERTY()
	FTestDynamicMulticastDelegate OnTestDynamicMulticastDelegate;

	//DECLARE_EVENT(UManipulatable, FActorGrabbed)
	//FActorGrabbed& OnActorGrabbedEvent() { return OnActorGrabbed; }
};


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FComponentSnapped, const USceneComponent *, GrabbedComponent, const UPrimitiveComponent *, SnappedToComponent);



UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API UObjectManipulator : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UObjectManipulator();

	// State
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EGrabMode GrabMode;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EManipulationMode ManipulationMode;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ETransformMode2 LockTransform;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EScaleType LockScale;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ELockAxis2 LockAxis;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESnapMode SnapMode;
	UPROPERTY(EditAnywhere)
	float RayLength;
	UPROPERTY(EditAnywhere)
	float ScaleScale;
	UPROPERTY(EditAnywhere)
	bool DebugDraw;

	UPROPERTY(BlueprintReadWrite)
	bool IsGrabbing;
	UPROPERTY(BlueprintReadWrite)
	bool IsFirstManipulator;
	UPROPERTY(BlueprintReadOnly)
	bool IsTwoPointMode;


protected:
	//FVector LastImpactPoint;
	FTransform	StartTransform;
	FTransform	StartObjectTransform;
	FVector		StartImpactLocation;

	FVector		ObjectToImpactOffset;		// world vector from pivot point of manipulated object, to ray impact point
	FVector		RelativeObjectToImpactOffset;

	float		ManipulatorToImpactDistance;	// length from manipulator to impact point

	FTransform	LocalManipulatorToPuppetDelta;
	FVector		LocalManipulatorToPuppetOffset; // actually: RelativeManipulatorToImpactPoint;

	// 2 Point Manipulation
	FVector		StartMultipointScale;
	FVector		StartDeltaAttackPoint;
	FVector		DeltaAttackPoint;
	float		DeltaScale;
	FVector		StartObjectToImpactOffset;		// world vector from pivot point of manipulated object, to ray impact point
	FVector		StartLocalManipulatorToPuppetOffset;


	// Gizmo Helper
	FVector GizmoTargetLocation;
	FVector GizmoTargetRotation;
	FVector GizmoTargetScale;

	// References
	TWeakObjectPtr<const class UObjectManipulator> OtherManipulator;
	TWeakObjectPtr<AActor> ManipulatedActor;
	TWeakObjectPtr<USceneComponent> ManipulatedComponent;

	// Event helper
	bool SnappedDoOnce = false;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;


	virtual void TransformOnStick();
	virtual void TransformHooked();
	virtual void TransformMirrored();
	virtual void TransformGizmo();

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void SetTargetLocation(FVector TargetLocation, ESnapMode Snap);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void SetTargetRotation(FRotator TargetRotation, ESnapMode Snap);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void SetTargetScale(FVector TargetScale, ESnapMode Snap);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void AddTargetRotation(FRotator TargetRotation, ESnapMode Snap);
	virtual void AddTargetQuat(FQuat TargetRotation, ESnapMode Snap);
	virtual void AddTargetQuatLocal(FQuat TargetRotation, ESnapMode Snap);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void AddTargetLocation(FVector TargetLocation, ESnapMode Snap);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual FVector CalculateScale();

	virtual void UpdateOnTwoPointManipulation();

	virtual void RegisterObject(FTransform ObjectTransform, FVector ImpactPoint);


	virtual bool SnapToPosition(FVector CurrentPosition, ESnapMode SnappingMode, FVector &OutSnappedPosition);

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual bool ShootRay(FHitResult &Out);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void RegisterActor(AActor* Object, FVector ImpactPoint);
	//virtual void RegisterActor_Implementation(const AActor &Object);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void RegisterActorAs(AActor* Object, FVector ImpactPoint, EManipulationMode Mode = EManipulationMode::MM_Stick, ETransformMode2 Transforming = ETransformMode2::TM_FullTransform, ELockAxis2 LockAlong = ELockAxis2::LA_None);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void RegisterComponent(USceneComponent* Object, FVector ImpactPoint);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void RegisterComponentAs(USceneComponent* Object, FVector ImpactPoint, EManipulationMode Mode = EManipulationMode::MM_Stick, ETransformMode2 Transforming = ETransformMode2::TM_FullTransform, ELockAxis2 LockAlong = ELockAxis2::LA_None);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void Release();


	UFUNCTION()
	void GrabbedObjectGrabbedBy(const class UObjectManipulator *Manipulator, const USceneComponent *Component);
	UFUNCTION()
	void GrabbedObjectReleasedBy(const class UObjectManipulator *Manipulator, const USceneComponent *Component);




	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DancingMeshes|Manipulator")
	virtual USceneComponent* GetManipulatedComponent() const {
		return ManipulatedComponent.Get();
	}
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DancingMeshes|Manipulator")
		virtual AActor* GetManipulatedActor() const {
		return ManipulatedActor.Get();
	}
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DancingMeshes|Manipulator")
	virtual FVector PointOfAttack() const {
		return (this->GetComponentLocation() + (this->GetForwardVector() * this->ManipulatorToImpactDistance));
	}
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DancingMeshes|Manipulator")
	virtual FTransform GetManipulatedObjectTransform() const {
		if (GrabMode == EGrabMode::GM_Actor) {
			return ManipulatedActor->GetActorTransform();
		}
		else {
			return ManipulatedComponent->GetComponentTransform();
		}
	}


	UPROPERTY(BlueprintAssignable, Category = "DancingMeshes|Manipulator")
	FComponentSnapped OnSnappedToPrimitive;

};

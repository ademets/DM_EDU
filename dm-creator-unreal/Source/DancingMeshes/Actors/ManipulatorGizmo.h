// Copyright Alex Demets

#pragma once

#include "GameFramework/Actor.h"


#include "../Components/ObjectManipulator.h"

#include "ManipulatorGizmo.generated.h"

#define ECC_SelectTraceChannel ECC_GameTraceChannel3 

UENUM(BlueprintType)
enum class EGizmoMode : uint8
{
	GM_UniversalGizmo	UMETA(DisplayName = "Universal Gizmo"),
	GM_Translation		UMETA(DisplayName = "Translation Gizmo"),
	GM_Rotation			UMETA(DisplayName = "Rotation Gizmo"),
	GM_Scale			UMETA(DisplayName = "Scale Gizmo"),
	GM_Joint			UMETA(DisplayName = "Joint Gizmo")
};

UCLASS()
class DANCINGMESHES_API AManipulatorGizmo : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AManipulatorGizmo();

	UPROPERTY(BlueprintReadWrite)
	EGizmoMode GizmoMode;

protected:
	TWeakObjectPtr<USceneComponent> BoundComponent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	//virtual void Setup(const USceneComponent * BindToComponent, )

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void BindTo(USceneComponent * BindToComponent) {
		BoundComponent = BindToComponent;
	}

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void SetBounds(FVector Origin, FVector BoxExtends) {
		;
	}

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
		virtual void BoundsFrom(FVector Origin, FVector BoxExtends) {
		;
	}

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual USceneComponent * GetBoundComponent() const {
		return BoundComponent.Get();
	}
	
	
};

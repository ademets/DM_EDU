// Copyright Alex Demets

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "SelectorComponent.generated.h"

#ifndef ECC_SnapTraceChannel
	#define ECC_SnapTraceChannel ECC_GameTraceChannel4 
#endif // !ECC_SnapTraceChannel


UENUM(BlueprintType)
enum class ESelectorTraceType : uint8 
{
	STT_RayTrace,
	STT_SphereTrace,
	STT_Combined
};

UENUM(BlueprintType)
enum class ESelectorSelectionMode : uint8
{
	SSM_SingleSelection,
	SSM_MultiSelection
};

UENUM(BlueprintType)
enum class ESelectorSnapMode : uint8
{
	SSM_Origin,
	SSM_Surface,
	SSM_Socket,
	SSM_Grid,
	SSM_Smart
};

UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API USelectorComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USelectorComponent();

	UPROPERTY(BlueprintReadWrite)
	ESelectorTraceType TraceType;
	UPROPERTY(BlueprintReadWrite)
	ESelectorSelectionMode Selection;
	UPROPERTY(BlueprintReadWrite)
	ESelectorSnapMode SnapMode;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void Setup(ESelectorTraceType Type, ESelectorSelectionMode Mode, ESelectorSnapMode SnapTo);

	virtual bool TraceSelection(ESelectorTraceType _TraceType, TArray<FHitResult> &_Hits);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Tools|Selector")
	virtual bool SnapToSelection( float Length, float Radius, FVector &OutSnappedPosition );
	
};


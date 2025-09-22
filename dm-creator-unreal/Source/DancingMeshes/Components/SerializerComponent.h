// Copyright Alexander Demets

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SerializerComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API USerializerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USerializerComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Serializer")
	virtual void Dump(bool AnimAbsoluteRotation = false);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Serializer")
		virtual void Dump2();

private:
	virtual FTransform LhsToRhsTransform(FTransform &In);

	//void UnrealToYoctoMatrix(FMatrix & In, yocto::mat4f & Out);
	
};

// Copyright Alex Demets

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Runtime/Engine/Classes/GameFramework/Actor.h"

#include "AnimatedJointComponent.h"

#include "JointManagerComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API UJointManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UJointManagerComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// possible data structures:
	//        Joint       Child Indices
	//          v             v
	// TMap<UAnimatedJoint, int[]> JointHierachy
	// TPair<UAnimatedJoint, int[]> JointHierachy
	// 
	// .. this version holds all joints in flat hierachy. Childs of each joint are represented as indices in array
	// .. + same mapping as GLTF
	// .. - not easy parralelizable? (hierachical tree structure could spawn multiple jobs based on hierachy)
	// 
	// 

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Animation")
	virtual FString GetHierachy () {

		AActor *root = this->GetOwner();

		TArray<UAnimatedJointComponent *> jointComponents;
		root->GetComponents<UAnimatedJointComponent>(jointComponents);

		FString jointString;

		for (auto *joint : jointComponents) {
			jointString += joint->GetReadableName();
			jointString += ";";
		}

		return jointString;
	}

};

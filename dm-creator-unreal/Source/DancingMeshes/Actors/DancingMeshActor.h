// Copyright Alex Demets

#pragma once

#include "Runtime/Engine/Classes/GameFramework/Actor.h"

//#include "Animation/AnimatedJointComponent.h"

#include "DancingMeshActor.generated.h"

UCLASS()
class DANCINGMESHES_API ADancingMeshActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADancingMeshActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//virtual const char* Serialize(UAnimatedJointComponent* JointBase, bool SerializeChilds);
	
};

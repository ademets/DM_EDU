// Copyright Alexander Demets

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "../Animation/AnimatedJointComponent.h"

#include "ArniIkTestComponent.generated.h"

enum EArniJointIkType {
	JIK_Root,
	JIK_NormalJoint,
	JIK_SubBase,	// Tree branching points \_/ (subscore being joint in question)
	JIK_Endpoint,
	JIK_EndEffector
};

struct SJointPackage {
	TArray<UAnimatedJointComponent *> JointComponentReferences{};
	TArray<int> JointParentIndex{};
	TArray<FTransform> JointTransforms{};
	TArray<FVector> JointPositions{};
	TArray<FVector> PreviousJointPositions{};
	TArray<FQuat> JointRotations{};
	TArray<FQuat> PreviousJointRotations{};
	TArray<float> JointLengths{};
	TArray<EArniJointIkType> JointType{};
	TArray<float> EffectorStrength{};
	// computed:
	TArray<TArray<int>> JointChildsIndices{ {} };
	TArray<int> RootJoints;
	TArray<int> BasicJoints;
	TArray<int> SubBases;
	TArray<int> EndPoints;
	TArray<int> EndEffectors;
	float TotalLength;
};

struct SJointIk {
	TArray<UAnimatedJointComponent *> JointComponentReferences;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API UArniIkTestComponent : public UActorComponent
{
	GENERATED_BODY()
	
	SJointPackage Joints;
	float Tolerance = 0.01f;
	int MaxIterations = 10;
	FVector TargetPosition;


public:	
	// Sets default values for this component's properties
	UArniIkTestComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void FillFromJointComponents(TArray<UAnimatedJointComponent *> JointComponents) 
	{
		int NumberOfJoints = JointComponents.Num();

		Joints.JointComponentReferences.Reset(NumberOfJoints);
		Joints.JointParentIndex.Reset(NumberOfJoints);
		Joints.JointTransforms.Reset(NumberOfJoints);
		Joints.JointPositions.Reset(NumberOfJoints);
		Joints.PreviousJointPositions.Reset(NumberOfJoints);
		Joints.JointRotations.Reset(NumberOfJoints);
		Joints.PreviousJointRotations.Reset(NumberOfJoints);
		Joints.JointLengths.Reset(NumberOfJoints);
		Joints.JointType.Reset(NumberOfJoints);
		Joints.EffectorStrength.Reset(NumberOfJoints);
		// computed:
		Joints.JointChildsIndices.Reset(NumberOfJoints);
		Joints.RootJoints.Reset(0);
		Joints.BasicJoints.Reset(0);
		Joints.SubBases.Reset(0);
		Joints.EndPoints.Reset(0);
		Joints.EndEffectors.Reset(0);
		Joints.TotalLength = 0.0f;

		for (auto *J : JointComponents) {
			Joints.JointComponentReferences.Add(J);
		}

	}

	void MoveEndEffector(FVector Position) {}

	void Solve() {}

	void SolveBackward() {}

	void SolveForward() {}



		
};

// Copyright by Alexander Demets

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/SceneComponent.h"

#include "WigglyJointsComponent.generated.h"

// keywords:
// mass spring system, oscillatory motion, wiggly splines, runge-kutta, euler method

// links:
// https://www.myphysicslab.com/springs/2d-spring-en.html
// https://www.myphysicslab.com/springs/single-spring-en.html
// https://www.khanacademy.org/partner-content/pixar/simulation#hair-simulation-code


// two ways to go:
// 1st
// - keep fixed relative location, but flexible rotation
// - simulate each joint and propagate values forward
// + allows for indivitual controll of joints
// + is more physically correct
//
// 2nd
// - group of joints gets simplified to spring simulation of head and tail points
// - allow for rotation AND location offset
// - do IK inbetween to adjust node points accordingly
// + there is only 1 global value for stiffness/damping/mass for whole group and has to be tweaked for 'feels'
// + probably faster to solve each frame (not sure due to IK inbetween)

USTRUCT(BlueprintType)
struct FWigglyJointGroup
{ 
	GENERATED_BODY()

	// Primary values
	UPROPERTY(BlueprintReadWrite)
	TArray<USceneComponent*> InNodes;
	UPROPERTY(BlueprintReadWrite)
	TArray<USceneComponent*> OutNodes;
	UPROPERTY(BlueprintReadWrite)
	TArray<FVector> AnchorPositions;
	UPROPERTY(BlueprintReadWrite)
	TArray<bool>  IsNodeFixed;	// true for nodes, that are not spring connected, but follow node strictly
	TArray<float> Masses;
	TArray<float> Stiffness;
	TArray<float> Damping;

	UPROPERTY(BlueprintReadWrite)
	bool  FixedHead{ false };	// can movement of tail influence head
	UPROPERTY(BlueprintReadWrite)
	bool  FixedTail{ false };

	// Solver Settings
	UPROPERTY(BlueprintReadWrite)
	FVector Gravity{ 0.0f, 0.0f, -9.81f };
	UPROPERTY(BlueprintReadWrite)
	float TimeRate{ 1.0f };
	UPROPERTY(BlueprintReadWrite)
	float DefaultMass{ 1.0f };
	UPROPERTY(BlueprintReadWrite)
	float DefaultStiffness{ 100.0f };
	UPROPERTY(BlueprintReadWrite)
	float DefaultDamping{ 100.0f };

	enum class EWigglySolver { WS_EulerMethod, WS_RungeKutta, WS_AdaptiveEuler, WS_AdaptiveRungeKutta };
	EWigglySolver Solver{ EWigglySolver::WS_EulerMethod };
	enum class EWigglySolverMode { WSM_2D, WSM_3D };
	EWigglySolverMode ConstraintMode{ EWigglySolverMode::WSM_2D };

	// Accessors
	USceneComponent*& Head() { return InNodes[0]; };
	USceneComponent*& Tail() { return InNodes.Last(); };

	// Computed Values
	UPROPERTY(BlueprintReadOnly)
	TArray<FVector> OutPositions;
	TArray<FVector> Velocity;

	// Temp Values
	TArray<FVector> PreviousPositions;
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API UWigglyJointsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	TArray<FWigglyJointGroup> Groups;

public:	
	// Sets default values for this component's properties
	UWigglyJointsComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//void SetupSolver(float Gravity, float TimeStep, float TimeRate);


	UFUNCTION(BlueprintCallable, Category = "WigglySplines")
	void AddJointGroup(FWigglyJointGroup Group) {
		Groups.Add(Group);
	}
	UFUNCTION(BlueprintCallable, Category = "WigglySplines")
	void RemoveJointGroup(int Index) {
		Groups.RemoveAt(Index);
	}

	UFUNCTION(BlueprintCallable, Category = "WigglySplines")
	FWigglyJointGroup ComputeJointGroup(float DeltaTime, FWigglyJointGroup Group)
	{
		//FVector AnchorPosition;	// should be there
		//FVector NodePosition; // is currently there
		//FVector Velocity; // (currentpos - previouspos) / deltatime

		//float Mass;
		//float Stiffness;
		//float Damping;
		//FVector Gravity;

		////FVector Velocity = CurrentPosition - PreviousPosition;
		//FVector SpringForce = -Stiffness * (NodePosition - AnchorPosition);
		//FVector DampForce = Damping * (NodePosition - AnchorPosition);

		//FVector Force = SpringForce - DampForce + Mass * Gravity;

		//FVector Acceleration = Force / Mass;
		//FVector NewVelocity = Velocity + Acceleration * DeltaTime;
		//Velocity = NewVelocity;

		//FVector NewPosition = NodePosition + Velocity * DeltaTime;

		TArray<FVector>& OutPositions = Group.OutPositions;
		TArray<FVector>& PreviousPositions = Group.PreviousPositions;
		TArray<FVector>& Velocities = Group.Velocity;

		if (Group.InNodes.Num() > 0) {
			Group.AnchorPositions.SetNum(Group.InNodes.Num());
			for (int i = 0; i < Group.AnchorPositions.Num(); ++i) {
				Group.AnchorPositions[i] = Group.InNodes[i]->GetComponentLocation();
			}
		}

		if (Group.OutPositions.Num() != Group.AnchorPositions.Num()) {
			Group.OutPositions.SetNum(Group.AnchorPositions.Num());
			for (int i = 0; i < Group.OutPositions.Num(); ++i) {
				Group.OutPositions[i] = Group.AnchorPositions[i];
			}
		}

		if (Group.PreviousPositions.Num() != Group.AnchorPositions.Num()) {
			Group.PreviousPositions.SetNum(Group.AnchorPositions.Num());
			for (int i = 0; i < Group.OutPositions.Num(); ++i) {
				Group.PreviousPositions[i] = Group.AnchorPositions[i];
			}
		}

		if (Group.Velocity.Num() != Group.AnchorPositions.Num()) {
			Group.Velocity.SetNumZeroed(Group.AnchorPositions.Num());
		}
		
		
		for (int i = 0; i < Group.AnchorPositions.Num(); ++i)
		{
#if 1
			PreviousPositions[i] = OutPositions[i];	// [todo] replace by memcopy  of full array over to previouspos from outpos
			FVector AnchorPosition = Group.AnchorPositions[i];

			//if ((Group.IsNodeFixed[i] == true) && (Group.IsNodeFixed.IsValidIndex(i) == true)) {
			//	OutPositions[i] = AnchorPosition;
			//}
			//else {
				Velocities[i] = (OutPositions[i] - PreviousPositions[i]) / DeltaTime;
				FVector SpringForce = -Group.DefaultStiffness * (OutPositions[i] - AnchorPosition);
				FVector DampForce = Group.DefaultDamping * (OutPositions[i] - AnchorPosition);

				FVector Force = SpringForce - DampForce + Group.DefaultMass * Group.Gravity;

				FVector Acceleration = Force / Group.DefaultMass;

				Velocities[i] += Acceleration * DeltaTime;

				//PreviousPositions[i] = OutPositions[i];	// [todo] replace by memcopy  of full array over to previouspos from outpos
				OutPositions[i] = OutPositions[i] + Velocities[i] * DeltaTime;
#else
			FVector AnchorPosition = Group.AnchorPositions[i];

			//if ((Group.IsNodeFixed[i] == true) && (Group.IsNodeFixed.IsValidIndex(i) == true)) {
			//	OutPositions[i] = AnchorPosition;
			//}
			//else {
			Velocities[i] = (OutPositions[i] - PreviousPositions[i]) / DeltaTime;
			FVector SpringForce = -Group.DefaultStiffness * (OutPositions[i] - AnchorPosition);
			FVector DampForce = Group.DefaultDamping * (OutPositions[i] - AnchorPosition);

			FVector Force = SpringForce - DampForce + Group.DefaultMass * Group.Gravity;

			FVector Acceleration = Force / Group.DefaultMass;

			Velocities[i] += Acceleration * DeltaTime;

			PreviousPositions[i] = OutPositions[i];	// [todo] replace by memcopy  of full array over to previouspos from outpos
			OutPositions[i] = OutPositions[i] + Velocities[i] * DeltaTime;
#endif
			//}
		}

		if (Group.OutNodes.Num() != OutPositions.Num()) {
			return Group;
		}

		for (int i = 0; i < Group.OutNodes.Num(); ++i) {
			Group.OutNodes[i]->SetWorldLocation(OutPositions[i]);
		}	

		return Group;
	}	

	
};

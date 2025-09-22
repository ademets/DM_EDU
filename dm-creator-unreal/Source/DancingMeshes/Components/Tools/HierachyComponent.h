// Copyright Alex Demets

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/StaticMeshComponent.h"

#include "../../Animation/AnimatedJointComponent.h"

#include "HierachyComponent.generated.h"


UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API UHierachyComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHierachyComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION( BlueprintCallable, Category = "DancingMeshes" ) 
	static bool JointToJoint(const UAnimatedJointComponent *Child, const UAnimatedJointComponent *Parent) {
		return false;
	}

	UFUNCTION( BlueprintCallable, Category = "DancingMeshes" )
	static bool DuplicateJointChain(const UAnimatedJointComponent *Joint) {
		
		

		return true;
	}

	UFUNCTION( BlueprintCallable, Category = "DancingMeshes" )
	static UAnimatedJointComponent* Duplicate(USceneComponent *AttachTo, const UAnimatedJointComponent *SourceJoint) {
		
		// copy over joint scene nodes. AttachTo normally a "Childs" scene node
		// Joint_11
		// - MeshData
		// -- Mesh_1
		// -- Mesh_2
		// - Childs
		// -- Joint_21
		// -- Joint_22
		// - JointHelper (StaticMesh)

		AActor *baseActor   = AttachTo->GetOwner();
		AActor *sourceActor = SourceJoint->GetOwner();

		// create and initialize joint component
		UAnimatedJointComponent *joint = NewObject<UAnimatedJointComponent>(AttachTo, UAnimatedJointComponent::StaticClass());
		if (joint == nullptr) {
			return nullptr;
		}
		joint->SetWorldTransform(SourceJoint->GetComponentTransform());
		joint->RegisterComponent();
		joint->AttachToComponent(AttachTo, FAttachmentTransformRules::KeepWorldTransform);

		// create and initialize scenegraph structure, with SceneComponent containers (MeshData & Childs)
		USceneComponent *meshContainer = NewObject<USceneComponent>(joint, FName("MeshData"));
		meshContainer->SetWorldTransform(SourceJoint->GetChildComponent(0)->GetComponentTransform());
		meshContainer->RegisterComponent();
		meshContainer->AttachToComponent(joint, FAttachmentTransformRules::KeepRelativeTransform);
		USceneComponent *childContainer = NewObject<USceneComponent>(joint, FName("Childs"));
		childContainer->SetWorldTransform(SourceJoint->GetChildComponent(1)->GetComponentTransform());
		childContainer->RegisterComponent();
		childContainer->AttachToComponent(joint, FAttachmentTransformRules::KeepRelativeTransform);

		// in case of Mesh-Joint get it and initialize
		// code here would diverge, if Spline-joint, or ProdecuralMesh-joint
		UStaticMeshComponent *sourceMesh = Cast<UStaticMeshComponent>(SourceJoint->GetChildComponent(0)->GetChildComponent(0));
		UStaticMeshComponent *mesh = NewObject<UStaticMeshComponent>(meshContainer, FName("Mesh"));
		mesh->SetWorldTransform(sourceMesh->GetComponentTransform());
		mesh->SetStaticMesh(sourceMesh->GetStaticMesh());
		mesh->SetMaterial(0, sourceMesh->GetMaterial(0));
		mesh->SetCollisionProfileName(FName("DancingMeshProfile"));
		mesh->RegisterComponent();
		mesh->AttachToComponent(meshContainer, FAttachmentTransformRules::KeepWorldTransform);


		// add the JointMesh component, for visual cue, to where the joint 0 point is.
		// Would like to get rid of this component and replace with a immediate-mode overlay rendered component
		UStaticMeshComponent *jointHelperMesh = Cast<UStaticMeshComponent>(SourceJoint->GetChildComponent(2));
		if ( jointHelperMesh != nullptr ) 
		{
			UStaticMeshComponent *jmesh = NewObject<UStaticMeshComponent>(joint, FName("JointMesh"));
			jmesh->SetWorldTransform(jointHelperMesh->GetComponentTransform());
			jmesh->SetStaticMesh(jointHelperMesh->GetStaticMesh());
			jmesh->SetMaterial(0, jointHelperMesh->GetMaterial(0));
			jmesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			jmesh->RegisterComponent();
			jmesh->AttachToComponent(joint, FAttachmentTransformRules::KeepWorldTransform);
		}
		
		return joint;

	}

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	static bool DuplicateJoint(USceneComponent *AttachTo, const UAnimatedJointComponent *SourceJoint) {

		// copy over joint scene nodes. AttachTo normally a "Childs" scene node
		// Joint_11
		// - MeshData
		// -- Mesh_1
		// -- Mesh_2
		// - Childs
		// -- Joint_21
		// -- Joint_22
		AActor *baseActor;
		AActor *sourceActor;
		baseActor = AttachTo->GetOwner();
		sourceActor = SourceJoint->GetOwner();

		if (baseActor == sourceActor) {
			// don't need to copy over, since owner is the same, so simple attach to suffices
			return false;
		}

		UAnimatedJointComponent *joint = NewObject<UAnimatedJointComponent>( AttachTo, UAnimatedJointComponent::StaticClass());
		if (joint == nullptr) {
			return false;
		}
		joint->SetWorldTransform(SourceJoint->GetComponentTransform());
		joint->RegisterComponent();
		joint->AttachToComponent(AttachTo, FAttachmentTransformRules::KeepWorldTransform);

		USceneComponent *meshContainer = NewObject<USceneComponent>(joint, FName("MeshData"));
		meshContainer->SetWorldTransform(SourceJoint->GetChildComponent(0)->GetComponentTransform());
		meshContainer->RegisterComponent();
		meshContainer->AttachToComponent(joint, FAttachmentTransformRules::KeepRelativeTransform);

		USceneComponent *childContainer = NewObject<USceneComponent>(joint, FName("Childs"));
		childContainer->SetWorldTransform(SourceJoint->GetChildComponent(1)->GetComponentTransform());
		childContainer->RegisterComponent();
		childContainer->AttachToComponent(joint, FAttachmentTransformRules::KeepRelativeTransform);

		UStaticMeshComponent *jointHelperMesh = Cast<UStaticMeshComponent>(SourceJoint->GetChildComponent(2));
		if (jointHelperMesh != nullptr) {
			//UKismetSystemLibrary::PrintString(joint->GetWorld(), jointHelperMesh->GetName(), true, true, FLinearColor::Blue);

			UStaticMeshComponent *mesh = NewObject<UStaticMeshComponent>(joint, FName("JointMesh"));
			mesh->SetWorldTransform(jointHelperMesh->GetComponentTransform());
			mesh->SetStaticMesh(jointHelperMesh->GetStaticMesh());
			mesh->SetMaterial(0, jointHelperMesh->GetMaterial(0));
			mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			mesh->RegisterComponent();
			mesh->AttachToComponent(joint, FAttachmentTransformRules::KeepWorldTransform);
		}


		UStaticMeshComponent *sourceMesh = Cast<UStaticMeshComponent>(SourceJoint->GetChildComponent(0)->GetChildComponent(0));
		UStaticMeshComponent *mesh = NewObject<UStaticMeshComponent>(meshContainer, FName("Mesh"));
		mesh->SetWorldTransform(sourceMesh->GetComponentTransform());
		mesh->SetStaticMesh(sourceMesh->GetStaticMesh());
		mesh->SetMaterial(0, sourceMesh->GetMaterial(0));
		mesh->SetCollisionProfileName(FName("DancingMeshProfile"));
		mesh->RegisterComponent();
		mesh->AttachToComponent(meshContainer, FAttachmentTransformRules::KeepWorldTransform);

	
		return true;

	}
		
};

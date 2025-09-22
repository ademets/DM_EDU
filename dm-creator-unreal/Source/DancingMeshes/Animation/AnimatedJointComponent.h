// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "DancingMeshData.h"
#include "AnimationBaseComponent.h"

#include "Components/SceneComponent.h"


#include "AnimatedJointComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API UAnimatedJointComponent : public USceneComponent
{
	GENERATED_BODY()

public:

	TSharedPtr<FAnimationTrack> animTrack = nullptr;	// have a pointer to datastructure currently active
														// pointer goes to animTrack object in Base.
														// create with TSharedPtr<FAnimationTrack> track = MakeShareable( new FAnimationTrack( ) );
														// by pointing to Base animTrack, where data is stored, all objects not having a base (so static objects)
														// will use a lot less resources. also data access and manipulation is made a lot easier by having it stored
														// locally. 

	// data
	FAnimationJoint JointData;		// think about converting to pointer, and saving data in Base
									// this would allow the data to be all in one point for faster and easier traversal 
	// state variables
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=DancingMeshes)
	int CurrentFrameIndex;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = DancingMeshes)
	int MaxFrameIndex;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = DancingMeshes)
	bool IsPlaying;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = DancingMeshes)
	bool IsDirty;	// just add to list if changed from previous frame
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = DancingMeshes)
	bool IsAnimated;	// only true if there is a animation key allocated (exceptions to it would be additional meshes to joints)
	
	// configuration
	int BufferSegmentSize	   = 10;
	int frameRate              = 10;

protected:
	// state variables
	float timeSinceLastFrame   = 0.0f;
	bool  isRegisteredWithBase = false;

	UAnimatedJointComponent *ParentJoint = nullptr;
	

public:	
	// Sets default values for this component's properties
	UAnimatedJointComponent();

	// Called when the game starts
	virtual void BeginPlay() override;
	
	// Called every frame
	virtual void TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction ) override;

	
	void Setup();

	void RegisterWithBase(UAnimationBaseComponent &Base) {
		animTrack = Base.AnimationTrack;
		if (animTrack.IsValid()) {
			isRegisteredWithBase = true;
			frameRate = animTrack->SampleRate;
		}
		
	}

	bool Duplicate(UAnimatedJointComponent *out) {

		out = DuplicateObject(this, this->GetOuter());

		//UKismetSystemLibrary::PrintString(out->GetOwner());

		return true;
	}

	void GetChildren(/*UAnimatedJointComponent *Joint, */ TArray<USceneComponent *> &Children) {
		//TArray<USceneComponent *> Children;
		this->GetChildComponent(1)->GetChildrenComponents(false, Children);
		//return Children;
	}

	USceneComponent* GetMeshDataContainer() {
		return this->GetChildComponent(0);
	}
	USceneComponent* GetJointChildrenContainer() {
		return this->GetChildComponent(1);
	}

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	UAnimatedJointComponent* GetParentJoint() {
		return  ((UAnimatedJointComponent*)this->GetAttachParent()->GetAttachParent());
	}

	FTransform GetJointTransform() {

		FTransform Out;

		UAnimatedJointComponent *parent = this->GetParentJoint();

		if (!parent) {
			Out = FTransform();
			return Out;
		}

		FTransform parentTransform = parent->GetComponentTransform();
		FTransform childTransform = this->GetComponentTransform();

		childTransform.SetToRelativeTransform(parentTransform);

		Out = childTransform;


		return Out;

	}



//	void SetCurrentTime(float Time);

//	void SetCurrentFrame(uint32 Frame);
	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void Play();

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void Stop(bool JumpToStart = false);

	//UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	// don't expose to blueprint, due to it not updating MaxFrameIndex
	bool RecordFrameAt(int FrameIndex, bool InsertFrame, bool CheckForMaxFrameIndex = false);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void RecordFrame(bool InsertFrame = true);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void UpdateFrame();

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void RemoveFrame(int FrameIndex);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void RecordDefaultPose();

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void SetToDefaultPose();


	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void SetFrame(int FrameIndex, bool Truncate);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void NextFrame();

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	void PreviousFrame();


};

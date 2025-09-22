// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimatedJointComponent.h"

#include "Kismet/KismetMathLibrary.h"


// Sets default values for this component's properties
UAnimatedJointComponent::UAnimatedJointComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	Setup();
}

// Called when the game starts
void UAnimatedJointComponent::BeginPlay()
{
	Super::BeginPlay();

	Setup();
}

// Resets the component
void UAnimatedJointComponent::Setup()
{
	//JointData.Frames.SetNum(1);
	//JointData.Frames[0].FrameData = FTransform(this->RelativeRotation, this->RelativeLocation, this->RelativeScale3D);
	CurrentFrameIndex = -1;
	MaxFrameIndex = -1;
	IsPlaying = false;
	IsDirty = false;
	timeSinceLastFrame = 0.0f;
	isRegisteredWithBase = false;
}

// Called every frame
void UAnimatedJointComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
	Super::TickComponent( DeltaTime, TickType, ThisTickFunction );

	// init properties
	bool isInterpolated = true;
	bool isLooping = true;
	if (isRegisteredWithBase) {
		isInterpolated = animTrack->Interpolated;
		isLooping = animTrack->Loop;
	}


	if (IsPlaying) {
		
		if (timeSinceLastFrame >= (1.0 / (float)frameRate)) {

			timeSinceLastFrame = 0.0;

			CurrentFrameIndex += 1;

			if (CurrentFrameIndex > MaxFrameIndex)
				CurrentFrameIndex = 0;

			
			if ((JointData.Frames.Num() > MaxFrameIndex) && !isInterpolated) {
				this->SetRelativeTransform(JointData.Frames[CurrentFrameIndex].FrameData);
			}
#if UE_BUILD_DEBUG
			else {
				UE_LOG(General, Warning, TEXT("Tried to access out of bounds. Array length: %s; Values: %s"), JointData.Frames.Num(), *key.FrameData.ToString());
			}
#endif
		}

		if (isInterpolated) {
			FTransform target = JointData.Frames[CurrentFrameIndex].FrameData;
			FTransform current = this->GetRelativeTransform();
			FTransform result = UKismetMathLibrary::TInterpTo(current, target, DeltaTime, (float)frameRate);
			//FTransform result = UKismetMathLibrary::TInterpTo(current, target, timeSinceLastFrame + DeltaTime, (float)frameRate);
			this->SetRelativeTransform(result);
			//this->SetWorldTransform(result);
		}

		timeSinceLastFrame += DeltaTime;
	}
}

bool UAnimatedJointComponent::RecordFrameAt(int FrameIndex, bool InsertFrame, bool CheckForMaxFrameIndex) {

	if (CheckForMaxFrameIndex) {
		if (FrameIndex > MaxFrameIndex) {
			return false;
		}
	}

	FAnimationPoint key;
	// calculate relative transform and update node transform
	//FTransform parent_transform = this->GetAttachParent()->GetComponentTransform();
	//FTransform child_transform = this->GetComponentTransform();
	//child_transform.SetToRelativeTransform(parent_transform);
	//key.FrameData = child_transform;
	key.FrameDataAbsolute = this->GetComponentTransform();
	//FIX ME: Need 2 different DATASETS for GLTF and internal animation system!! Look into that!!!!
	//FIX ME: Need 2 different DATASETS for GLTF and internal animation system!! Look into that!!!!
	//FIX ME: Need 2 different DATASETS for GLTF and internal animation system!! Look into that!!!!
	key.FrameDataGltfExport = this->GetJointTransform();
	key.FrameData = FTransform(this->GetRelativeRotation(), this->GetRelativeLocation(), this->GetRelativeScale3D());
	key.FrameNumber = FrameIndex;
	key.Locked = false;

	if (InsertFrame) {
		JointData.Frames.Insert(key, FrameIndex);
	}
	else {
		JointData.Frames[FrameIndex] = key;
	}

	return true;

}

void UAnimatedJointComponent::RecordFrame(bool InsertFrame)
{
	CurrentFrameIndex++;

	if (JointData.Frames.Num() <= CurrentFrameIndex)
		JointData.Frames.SetNum(CurrentFrameIndex + BufferSegmentSize);

	//JointData.Frames[CurrentFrameIndex] = key;
	if (CurrentFrameIndex < MaxFrameIndex) {
		this->RecordFrameAt(CurrentFrameIndex, true, false);
	}
	else {
		this->RecordFrameAt(CurrentFrameIndex, false, false);
	}
	MaxFrameIndex++;
	//this->RecordFrameAt(CurrentFrameIndex, InsertFrame, false);

	//if (MaxFrameIndex < CurrentFrameIndex)
	//	MaxFrameIndex = CurrentFrameIndex;
	

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, key.FrameData.ToString());
#if UE_BUILD_DEBUG
	UE_LOG(General, Warning, TEXT("Array length: %s; Values: %s"), JointData.Frames.Num(), *key.FrameData.ToString());
#endif
}

void UAnimatedJointComponent::UpdateFrame() {

	RecordFrameAt(CurrentFrameIndex, false, false);

}

void UAnimatedJointComponent::RecordDefaultPose() {

	JointData.DefaultPose = FTransform(this->GetRelativeRotation(), this->GetRelativeLocation(), this->GetRelativeScale3D());
	
}

void UAnimatedJointComponent::SetToDefaultPose() {

	this->SetRelativeRotation(JointData.DefaultPose.GetRotation());
	this->SetRelativeLocation(JointData.DefaultPose.GetLocation());
	this->SetRelativeScale3D(JointData.DefaultPose.GetScale3D());
}

void UAnimatedJointComponent::Play()
{
	IsPlaying = true;
	CurrentFrameIndex = 0;
}

void UAnimatedJointComponent::Stop(bool JumpToStart)
{
	IsPlaying = false;
	if (JumpToStart)
		CurrentFrameIndex = 0;

	this->SetRelativeTransform(JointData.Frames[CurrentFrameIndex].FrameData);

	timeSinceLastFrame = 0.0f;
}

void UAnimatedJointComponent::RemoveFrame(int FrameIndex) {

	if ((MaxFrameIndex > 0) && (FrameIndex >= 0) && (FrameIndex < MaxFrameIndex)) {
		JointData.Frames.RemoveAt(FrameIndex, 1, true);
		MaxFrameIndex -= 1;
	}
#if UE_BUILD_DEBUG
	UE_LOG(General, Warning, TEXT("Tried to remove Frame out of bounds. Tried to delete FrameIndex %s; MaxFrameIndex: %s"), FrameIndex, MaxFrameIndex);
#endif
}

void UAnimatedJointComponent::SetFrame(int FrameIndex, bool Truncate = false) {

	int TempFrameIndex = FrameIndex;
	if (Truncate) {

		if (TempFrameIndex > MaxFrameIndex) {

			do {
				TempFrameIndex = TempFrameIndex - (MaxFrameIndex + 1);
			} while (TempFrameIndex > MaxFrameIndex);

			CurrentFrameIndex = TempFrameIndex;
		}
		else if (TempFrameIndex < 0) {

			do {
				TempFrameIndex = (MaxFrameIndex + 1) + TempFrameIndex;
			} while (TempFrameIndex < MaxFrameIndex);

			CurrentFrameIndex = TempFrameIndex;
		}
	}

	if ((TempFrameIndex <= MaxFrameIndex) && (TempFrameIndex >= 0)) {

		CurrentFrameIndex = TempFrameIndex;
		this->SetRelativeTransform(JointData.Frames[TempFrameIndex].FrameData);
	}	
}

void UAnimatedJointComponent::NextFrame() {

	SetFrame(CurrentFrameIndex + 1, true);

}

void UAnimatedJointComponent::PreviousFrame() {

	SetFrame(CurrentFrameIndex - 1, true);
}
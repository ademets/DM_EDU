// Copyright Alex Demets

#pragma once

#include "DancingMeshData.h"

#include "Components/ActorComponent.h"
#include "AnimationBaseComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHES_API UAnimationBaseComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	//TMap<FString, TSharedPtr<FAnimationTrack>> Tracks;
	TSharedPtr<FAnimationTrack> AnimationTrack;

	UPROPERTY(EditAnywhere)
	int FrameRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FAnimationTrack Track;

public:	
	// Sets default values for this component's properties
	UAnimationBaseComponent();

	// Called when the game starts
	virtual void BeginPlay() override;
	
	// Called every frame
	virtual void TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction ) override;

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|Manipulator")
	virtual void SetNewFrameRate(int NewFrameRate) {
		FrameRate = NewFrameRate;
		if (AnimationTrack.IsValid()) {

			AnimationTrack.Get()->SampleRate = NewFrameRate;
		}
	}

	void Setup() {

		if (!AnimationTrack.IsValid()) {
			AnimationTrack = MakeShareable(new FAnimationTrack());
		}

		AnimationTrack.Get()->Name			= FString("Default");
		AnimationTrack.Get()->Interpolated	= true;
		AnimationTrack.Get()->Loop			= true;
		AnimationTrack.Get()->PingPong		= false;
		AnimationTrack.Get()->SampleRate	= FrameRate;

	}

	void AddJoint(FAnimationJoint &Joint) {
		AnimationTrack.Get()->Joints.Add(Joint);
	}

	void CreateNewTrack(FString trackName) {
		if (!AnimationTrack.IsValid()) {
			AnimationTrack = MakeShareable(new FAnimationTrack());
		}
		else {
			AnimationTrack.Get()->Name = trackName;
			//AnimationTrack.Get()->
		}
	}


		
	
};

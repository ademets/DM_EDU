#pragma once

#include "DancingMeshData.generated.h"

// md5 file format: http://www.3dgep.com/loading-and-animating-md5-models-with-opengl/#The_.md5anim_Header
//					https://modwiki.xnet.fi/MD5_(file_format)

UENUM(BlueprintType)
enum class EAnimationDirection : uint8 {
	AD_Forward	UMETA(DisplayName = "Forward"),
	AD_Backward	UMETA(DisplayName = "Backward")
};

USTRUCT(BlueprintType)
struct FAnimationPoint {

	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	FTransform FrameData;		// holds transform data, think about using quat + position vector maybe

	UPROPERTY(EditAnywhere)
	FTransform FrameDataAbsolute;	// holds transform data, think about using quat + position vector maybe

	UPROPERTY(EditAnywhere)
	FTransform FrameDataGltfExport;	// different calculated, for gltf export.
	
	UPROPERTY(EditAnywhere)
	FVector RelativeMeshScale;	// for additional non-hierachy-influencing scales
	
	UPROPERTY(EditAnywhere)
	float TimeStamp;			// not needed probably
	
	UPROPERTY(EditAnywhere)
	int FrameNumber;			// use as information on which frame the FrameData is valid
	
	UPROPERTY(EditAnywhere)
	bool Locked;				// if true, don't interpolate towards next point transform, even if interpolation is enabled

	FAnimationPoint() {}
};

USTRUCT(BlueprintType)
struct FAnimationJoint {

	GENERATED_BODY()

	// Ids
	UPROPERTY(EditAnywhere)
	int JointId;			// unique id in dancing mesh set
	UPROPERTY(EditAnywhere)
	int TrackId;			// current track id being used

	// animation data
	UPROPERTY(EditAnywhere)
	FTransform DefaultPose;	// holds the start pose / orientation / scale of the joint
	UPROPERTY(EditAnywhere)
	TArray<FAnimationPoint> Frames;

	// mesh data for serialization, change to struct at one point
	UPROPERTY(EditAnywhere)
	int MeshType;		// holds mesh information or reference if custom mesh

	// for hierachy serialization
	UPROPERTY(EditAnywhere)
	int ParentId;
	UPROPERTY(EditAnywhere)
	int ChildId;

	// linked list for quicker traversal
	FAnimationJoint* ParentPtr{ nullptr };
	FAnimationJoint* ChildPtr{ nullptr };

	FAnimationJoint() {}

};

// Main Data struct
// copy data over here, for replaying and saving dancing mesh object.
USTRUCT(BlueprintType)
struct FAnimationTrack {

	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
		FString Name;

	UPROPERTY(EditAnywhere)
		TArray<FAnimationJoint> Joints;

	UPROPERTY(EditAnywhere)
		int SampleRate; // FrameRate
	UPROPERTY(EditAnywhere)
		bool Interpolated;
	UPROPERTY(EditAnywhere)
		bool Loop;
	UPROPERTY(EditAnywhere)
		bool PingPong;
	UPROPERTY(EditAnywhere)
		EAnimationDirection Direction;

	FAnimationTrack() {}

};

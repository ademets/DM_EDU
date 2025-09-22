// Copyright Alexander Demets

#include "SerializerComponent.h"

#include "../Animation/AnimatedJointComponent.h"

// only needed for gengine, remove if not needed anymore
#include "CoreMinimal.h"

#include <EngineGlobals.h>
#include <Runtime/Engine/Classes/Engine/Engine.h>

#include "GameFramework/Actor.h"
#include "Runtime/Engine/Classes/Components/StaticMeshComponent.h"
#include "Runtime/Engine/Classes/Engine/StaticMesh.h"
#include "Kismet/KismetSystemLibrary.h"


#include "fx/gltf.h"
//#include "yocto/yocto_math.h"
//#include "yocto/yocto_scene.h"
//#include "../External/yocto/ygl.h"
//#include "../External/yocto/yglio.h"


struct vec4 {
	float x, y, z, w;
};

FTransform USerializerComponent::LhsToRhsTransform(FTransform & In)
{
	//FMatrix rot;
	//rot.
	return FTransform();
}

FTransform LhsZToRhsYTransform(FTransform &In, bool UseQuatRotation = false, bool AutoScale = true) {

	bool doItTheStupidWay = false;
	bool disableTransform = false;
	bool transformRotation = true;

	FTransform Out;

	if (disableTransform) {
		Out = In;
		if (AutoScale)
			Out.SetTranslation(Out.GetLocation() / 100.0f);
		return Out;
	}

	if (UseQuatRotation) {
		FQuat rot = FQuat::MakeFromEuler(FVector(-90.0, -90.0, 0.0));
		Out = In * rot;
	}
	else {
		FVector Pos = In.GetTranslation();//In.GetTranslation();
		FVector Scale = In.GetScale3D();//In.GetScale3D();
		FQuat   Rot = In.GetRotation();

		if (AutoScale) {
			Pos /= 100.0f;
			//Pos = Pos / 10.0f;
		}


		Pos = { Pos.X, Pos.Z, Pos.Y };
		Scale = { Scale.X, Scale.Z, Scale.Y };

		if (transformRotation) {
			if (doItTheStupidWay) {
				//Rot = Rot.Inverse();
				FVector Eulr = Rot.Euler();
				Eulr = { Eulr.X, -Eulr.Z, -Eulr.Y };

				Rot.MakeFromEuler(Eulr);
				Rot.Normalize();

			}
			else {
				Rot.Normalize();
				Rot = { Rot.X, Rot.Z, Rot.Y, Rot.W };
				Rot = Rot.Inverse();
				
			}
		}


		Out.SetTranslation(Pos);
		Out.SetScale3D(Scale);
		Out.SetRotation(Rot);
	}

	return Out;
}


//void UnrealToYoctoMatrix(FMatrix In, ygl::mat4f &Out, bool LhsZToRhsY = true) {
//
//	if (LhsZToRhsY) {
//		FTransform InTransform;
//		InTransform.SetFromMatrix(In);
//		In = LhsZToRhsYTransform(InTransform).ToMatrixWithScale();
//	}
//
//	FVector4 a, b, c, d;
//	a = In.GetColumn(0);
//	b = In.GetColumn(1);
//	c = In.GetColumn(2);
//	d = In.GetColumn(3);
//	//Out.x = { a.X, a.Y, a.Z, a.W };
//	//Out.y = { b.X, b.Y, b.Z, b.W };
//	//Out.z = { c.X, c.Y, c.Z, c.W };
//	//Out.w = { d.X, d.Y, d.Z, d.W };
//	Out.x = { a.X, b.X, c.X, d.X };
//	Out.y = { a.Y, b.Y, c.Y, d.Y };
//	Out.z = { a.Z, b.Z, c.Z, d.Z };
//	Out.w = { a.W, b.W, c.W, d.W };
//}
//
//void UnrealTransformToYoctoNode(FTransform InTransform, ygl::node &YoctoNode, bool UseMatrixAttribute = false, bool LhsZtoRhsY = true, bool AutoScale = true) {
//
//	if ( (!UseMatrixAttribute) && LhsZtoRhsY ) {
//		InTransform = LhsZToRhsYTransform(InTransform, false, AutoScale);
//	}
//
//	if (UseMatrixAttribute) {
//		FMatrix ueMat = InTransform.ToMatrixWithScale();
//		ygl::mat4f yoctoMatrix;
//		UnrealToYoctoMatrix(ueMat, yoctoMatrix, LhsZtoRhsY);
//		//todo: copy yoctoMatrix transform into yocto::node YoctoNode
//	}
//	else {
//		FVector ueScale = InTransform.GetScale3D();
//		FVector ueTrans = InTransform.GetTranslation();
//		FQuat   ueRot = InTransform.GetRotation();
//
//		YoctoNode.scale = { ueScale.X, ueScale.Y, ueScale.Z };
//		YoctoNode.translation = { ueTrans.X, ueTrans.Y, ueTrans.Z };
//		YoctoNode.rotation = { ueRot.X, ueRot.Y, ueRot.Z, ueRot.W };
//	}
//}

void UnrealTransformToFxNode(FTransform InTransform, fx::gltf::Node &OutNode, bool UseMatrixAttribute = false, bool LhsZtoRhsY = true, bool AutoScale = true) {

	if ((!UseMatrixAttribute) && LhsZtoRhsY) {
		InTransform = LhsZToRhsYTransform(InTransform, false, AutoScale);
	}

	if (UseMatrixAttribute) {
		FMatrix ueMat = InTransform.ToMatrixWithScale();
		//yocto::mat4f yoctoMatrix;
		//UnrealToYoctoMatrix(ueMat, yoctoMatrix, LhsZtoRhsY);
		//todo: copy yoctoMatrix transform into yocto::node YoctoNode
	}
	else {
		FVector ueScale = InTransform.GetScale3D();
		FVector ueTrans = InTransform.GetTranslation();
		FQuat   ueRot = InTransform.GetRotation();

		//OutNode.scale = { ueScale.X, ueScale.Y, ueScale.Z };
		//OutNode.translation = { ueTrans.X, ueTrans.Y, ueTrans.Z };
		//OutNode.rotation = { ueRot.X, ueRot.Y, ueRot.Z, ueRot.W };
		OutNode.scale = { { ueScale.X, ueScale.Y, ueScale.Z } };
		OutNode.translation = { { ueTrans.X, ueTrans.Y, ueTrans.Z } };
		OutNode.rotation = { { ueRot.X, ueRot.Y, ueRot.Z, ueRot.W} };
	}
}


// Sets default values for this component's properties
USerializerComponent::USerializerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void USerializerComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void USerializerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void USerializerComponent::Dump(bool AnimAbsoluteRotation)
{
	bool takeAbsoluteRotation = AnimAbsoluteRotation;

	bool useMatrixTransforms = false;
	bool lhsToRhsConversion = true;
	bool autoScale = true;
	bool attachDebugCoordinateMesh = false;

	// get path to internal gltf data used for export
	FString gltf_path = FPaths::Combine(*FPaths::ProjectDir(), *FString("Content/Data/gltf"));
	std::string mesh_file(TCHAR_TO_UTF8(*gltf_path));
	mesh_file.append("/Meshes.gltf");
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, gltf_path);

	// create scene struct
	fx::gltf::Document scene;
	fx::gltf::Document mesh_scene = fx::gltf::LoadFromText(mesh_file);
	
	if (mesh_scene.asset.empty()) {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Couldn't open file Meshes.gltf"));
	}

	// load mesh data from base file
	scene.accessors = mesh_scene.accessors;
	scene.bufferViews = mesh_scene.bufferViews;
	scene.meshes = mesh_scene.meshes;
	scene.materials = mesh_scene.materials;
	scene.buffers = mesh_scene.buffers;
	scene.buffers.front().uri = "fx_test_1.bin";

	AActor *baseActor = this->GetOwner();
	USceneComponent *baseRootComponent = this->GetOwner()->GetRootComponent();

	TArray<fx::gltf::Node> joint_nodes;

	// setup joint nodes, and add to node list
	TArray<UAnimatedJointComponent *> joints;
	baseActor->GetComponents<UAnimatedJointComponent>(joints);

	for (UAnimatedJointComponent *j : joints) {

		fx::gltf::Node node;
		FTransform trans = j->GetComponentTransform();

		//trans.SetScale3D(FVector::OneVector);

		FString name = j->GetReadableName();

		node.name = std::string(TCHAR_TO_UTF8(*name));
		UnrealTransformToFxNode(trans, node, useMatrixTransforms, lhsToRhsConversion, autoScale);

		//if (attachDebugCoordinateMesh)
		//	node.msh = scene->meshes.back();

		joint_nodes.Add(node);
	}

	// add children nodes
	for (int i = 0; i < joint_nodes.Num(); ++i) {

		// each joint_node has a corresponding ue4 AnimatedJoint object, which can be accessed with the runner variable
		UAnimatedJointComponent *parent_joint = joints[i];

		TArray<USceneComponent *> Children;
		parent_joint->GetChildren(Children);

		for (USceneComponent * sc : Children) {

			UAnimatedJointComponent *child_joint = Cast<UAnimatedJointComponent>(sc);

			if (child_joint != nullptr) {

				int child_index = joints.Find(child_joint);

				if (child_index != INDEX_NONE) {
					// calculate relative transform and update node transform
					//FTransform parent_transform = parent_joint->GetComponentTransform();
					//FTransform child_transform = child_joint->GetComponentTransform();
					//child_transform.SetToRelativeTransform(parent_transform);
					//child_transform.SetScale3D(FVector::OneVector);
					FTransform child_transform = child_joint->GetJointTransform();
					UnrealTransformToFxNode(child_transform, joint_nodes[child_index], useMatrixTransforms, lhsToRhsConversion, autoScale);

					// add child to list
					//joint_nodes[i].children.push_back(&joint_nodes[child_index]);
					joint_nodes[i].children.push_back(child_index);
				}
			
			}
		}
	}
	// ========================================================================

	// ANIMATION DATA EXTRACTION

	std::map<int, std::vector<float>> joint_frame_times = {};
	std::map<int, std::vector<vec4>> joint_rotations = {};


	int frames_per_second = 2, runner = 0;
	for (UAnimatedJointComponent *j : joints) {


		std::vector<float> frame_times;
		std::vector<vec4> rotations;

		for (int i = 0; i <= j->MaxFrameIndex; ++i) {
			auto animData = j->JointData.Frames[i];

			FTransform relativeTransform = animData.FrameDataGltfExport;
			FTransform absTransform = animData.FrameDataAbsolute;

			FTransform rhsRelativeTransform = (takeAbsoluteRotation) ? LhsZToRhsYTransform(absTransform) : LhsZToRhsYTransform(relativeTransform);
			float keyTime = (float)(animData.FrameNumber / (float)frames_per_second);

			frame_times.push_back(keyTime);

			FQuat rot = rhsRelativeTransform.GetRotation();
			rotations.push_back( { rot.X, rot.Y, rot.Z, rot.W } );

		}

		frame_times.shrink_to_fit();
		rotations.shrink_to_fit();

		joint_frame_times[runner] = frame_times;
		joint_frame_times[runner].shrink_to_fit();
		joint_rotations[runner] = rotations;
		joint_rotations[runner].shrink_to_fit();

		runner++;
	}

	// ANIMATION BUFFER FILLIN'

	fx::gltf::Animation animation;
	animation.name = "my_animation";

	fx::gltf::Buffer animation_buffer;
	animation_buffer.name = "animational data";

	if (!takeAbsoluteRotation)
		animation_buffer.uri = "export_anim.bin";
	else
		animation_buffer.uri = "export_anim_abs.bin";
	
	// ... fill with data ...
	// timekey | timekey | timekey | rotation | rotation | rotation | timekey | timekey | timekey | rotation | rotation | rot...
	//    ^-----------------------------^
	//              ^-----------------------------^
	// ...
	for (int i = 0; i < joints.Num(); ++i) {
		
		std::vector<float> &frame_times = joint_frame_times[i];
		std::vector<vec4> &rotations = joint_rotations[i];

		frame_times.shrink_to_fit();
		rotations.shrink_to_fit();

		if (frame_times.size() <= 0)
			continue;
		
		auto buffer_offset = animation_buffer.data.size();

		uint8_t *times = reinterpret_cast<uint8_t *>(&frame_times[0]);
		auto times_size = frame_times.size() * (sizeof(float) / sizeof(uint8_t));
		animation_buffer.data.insert(animation_buffer.data.end(), times, times + times_size);

		uint8_t *rotation_data = reinterpret_cast<uint8_t *>(&rotations[0]);
		auto rotations_size = rotations.size() * (sizeof(vec4) / sizeof(uint8_t));
		animation_buffer.data.insert(animation_buffer.data.end(), rotation_data, rotation_data + rotations_size);

		fx::gltf::BufferView frame_times_buffer_view;
		frame_times_buffer_view.buffer = 1;
		frame_times_buffer_view.byteLength = times_size;
		frame_times_buffer_view.byteOffset = buffer_offset;

		fx::gltf::BufferView anim_data_buffer_view;
		anim_data_buffer_view.buffer = 1;
		anim_data_buffer_view.byteLength = rotations_size;
		anim_data_buffer_view.byteOffset = buffer_offset + times_size;

		// add bufferviews to scene
		scene.bufferViews.push_back(frame_times_buffer_view);
		scene.bufferViews.push_back(anim_data_buffer_view);

		fx::gltf::Accessor frame_times_accessor;
		frame_times_accessor.bufferView = scene.bufferViews.size() - 2;
		frame_times_accessor.componentType = fx::gltf::Accessor::ComponentType::Float;
		frame_times_accessor.type = fx::gltf::Accessor::Type::Scalar;
		frame_times_accessor.count = frame_times.size();
		frame_times_accessor.max = std::vector<float>({ frame_times.back() }); //std::vector<float>({ 1.0f });
		frame_times_accessor.min = std::vector<float>({ 0.0f });

		fx::gltf::Accessor rotation_accessor;
		rotation_accessor.bufferView = scene.bufferViews.size() - 1; // the one before the last
		rotation_accessor.componentType = fx::gltf::Accessor::ComponentType::Float;
		rotation_accessor.type = fx::gltf::Accessor::Type::Vec4;
		rotation_accessor.count = rotations.size();
		//rotation_accessor.max = std::vector<float>({ 0.0f, 0.0f, 1.0f, 1.0f });
		//rotation_accessor.min = std::vector<float>({ 0.0f, 0.0f, 0.0f, -0.707f });

		// add accessors to scene
		scene.accessors.push_back(frame_times_accessor);
		scene.accessors.push_back(rotation_accessor);

		fx::gltf::Animation::Sampler sampler;
		fx::gltf::Animation::Channel channel;

		sampler.input = scene.accessors.size() - 2;
		sampler.output = scene.accessors.size() - 1;
		sampler.interpolation = fx::gltf::Animation::Sampler::Type::Linear;

		animation.samplers.push_back(sampler);

		channel.sampler = animation.samplers.size() - 1;
		channel.target.node = i;
		channel.target.path = "rotation";

		animation.channels.push_back(channel);
		
		
	}
	animation_buffer.byteLength = animation_buffer.data.size();
	scene.buffers.push_back(animation_buffer);


	scene.animations.push_back(animation);
	


	// ========================================================================
	// APPEND MESH NODES ONTO JOINTS

	TArray<fx::gltf::Node> mesh_nodes;

	for (UAnimatedJointComponent *j : joints) {
		
		UStaticMeshComponent *sm = Cast<UStaticMeshComponent>(j->GetChildComponent(0)->GetChildComponent(0));

		if (!sm) continue;

		FString mesh_name;
		sm->GetStaticMesh()->GetName(mesh_name);

		//FTransform trans = sm->GetRelativeTransform(); //sm->GetComponentTransform(); // sm->GetRelativeTransform();
		FTransform mesh_transform = sm->GetComponentTransform();
		mesh_transform.SetToRelativeTransform(j->GetComponentTransform());
		mesh_transform.SetLocation(FVector::ZeroVector);
		//mesh_transform.SetScale3D(mesh_transform.GetScale3D() * 100.0f);

		fx::gltf::Node mesh_node;
		mesh_node.name = std::string(TCHAR_TO_UTF8(*mesh_name));
		//mesh_node.msh = scene->meshes[1]; //scene->meshes.front();
		//FIX: actually export mesh that is drawn
		mesh_node.mesh = 1;		
		UnrealTransformToFxNode(mesh_transform, mesh_node, useMatrixTransforms, lhsToRhsConversion, autoScale);

		mesh_nodes.Add(mesh_node);
	}

	// add meshes to joints
	for (int i = 0; i < mesh_nodes.Num(); ++i) {
		//joint_nodes[i].children.push_back(&mesh_nodes[i]);
		joint_nodes[i].children.push_back(joint_nodes.Num() + i);
	}

	//-----------------------------------------------------------------------

	// define exported scene
	fx::gltf::Scene my_scene;
	my_scene.name = "My Scene Rocks 12";

	// add joint nodes to scene
	for (int i = 0; i < joint_nodes.Num(); ++i) {
		//scene->nodes.push_back(&joint_nodes[i]);
		//my_scene.nodes.push_back(&joint_nodes[i]);
		scene.nodes.push_back(joint_nodes[i]);
	}
	// add mesh nodes to scene
	for (int i = 0; i < mesh_nodes.Num(); ++i) {
		//scene->nodes.push_back(&mesh_nodes[i]);
		//my_scene.nodes.push_back(&mesh_nodes[i]);
		scene.nodes.push_back(mesh_nodes[i]);
	}

	//if (&joint_nodes[0] != nullptr) my_scene.nodes.push_back(&joint_nodes[0]);
	if (joint_nodes.Num() > 0) my_scene.nodes.push_back(0);

	scene.scenes.push_back(my_scene);


	FString save_path = FPaths::ProjectUserDir();
	std::string save_file(TCHAR_TO_UTF8(*save_path));
	if (!takeAbsoluteRotation)
		save_file.append("Export/exported2.gltf");
	else
		save_file.append("Export/exported_abs2.gltf");

	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, save_path);

	

	fx::gltf::Save(scene, save_file, false);
	//fx::gltf::Save(mesh_scene, "D:\\export.gltf", false);


	//for (auto &buffer : scene.buffers) {
	//	buffer.SetEmbeddedResource();
	//}
	//fx::gltf::Save(scene, "exported_embedded.gltf", false);

	//for (auto &buffer : scene.buffers) {
	//	buffer.uri.clear();
	//}
	//fx::gltf::Save(scene, "exported.glb", true);


}

void USerializerComponent::Dump2() {}

//void USerializerComponent::Dump()
//{
//	
//	bool useMatrixTransforms = false;
//	bool lhsToRhsConversion = true;
//	bool autoScale = true;
//	bool attachDebugCoordinateMesh = false;
//
//	// creates the gltf scene, which holds all the data and gets serialized
//	yocto::gltf_scene_group *scene = new yocto::gltf_scene_group;
//
//	// setup and add mesh nodes
//	yocto::gltf_scene_group *mesh_group;
//	mesh_group = yocto::load_scenes("c:/dm/gltf/Meshes.gltf", false, true);
//	// load meshes into main main scene file
//	scene->meshes.insert(scene->meshes.end(), mesh_group->meshes.begin(), mesh_group->meshes.end());
//
//	AActor *baseActor = this->GetOwner();
//	USceneComponent *baseRootComponent = this->GetOwner()->GetRootComponent();
//
//	TArray<UAnimatedJointComponent *> joints;
//	baseActor->GetComponents<UAnimatedJointComponent>(joints);
//
//	TArray<yocto::gltf_node> joint_nodes;
//
//	// setup joint nodes, and add to node list
//	for (UAnimatedJointComponent *j : joints) {
//
//		yocto::gltf_node node;
//		FTransform trans = j->GetComponentTransform();
//
//		trans.SetScale3D(FVector::OneVector);
//
//		FString name = j->GetReadableName();
//
//		node.name = std::string(TCHAR_TO_UTF8(*name));
//		UnrealTransformToYoctoNode(trans, node, useMatrixTransforms, lhsToRhsConversion, autoScale);
//
//		if (attachDebugCoordinateMesh)
//			node.msh = scene->meshes.back();
//
//		joint_nodes.Add(node);
//	}
//
//	// add children nodes
//	for (int i = 0; i < joint_nodes.Num(); ++i) {
//
//		// each joint_node has a corresponding ue4 AnimatedJoint object, which can be accessed with the runner variable
//		UAnimatedJointComponent *parent_joint = joints[i];
//
//		TArray<USceneComponent *> Children;
//		parent_joint->GetChildren(Children);
//
//		for (USceneComponent * sc : Children) {
//
//			UAnimatedJointComponent *child_joint = Cast<UAnimatedJointComponent>(sc);
//
//			if (child_joint != nullptr) {
//
//				int child_index = joints.Find(child_joint);
//
//				if (child_index != INDEX_NONE) {
//					// calculate relative transform and update node transform
//					FTransform parent_transform = parent_joint->GetComponentTransform();
//					FTransform child_transform = child_joint->GetComponentTransform();
//					child_transform.SetToRelativeTransform(parent_transform);
//					child_transform.SetScale3D(FVector::OneVector);
//					UnrealTransformToYoctoNode(child_transform, joint_nodes[child_index], useMatrixTransforms, lhsToRhsConversion, autoScale);
//
//					// add child to list
//					joint_nodes[i].children.push_back(&joint_nodes[child_index]);
//				}
//			
//			}
//		}
//	}
//	// ========================================================================
//	
//
//	TArray<yocto::gltf_node> mesh_nodes;
//
//	for (UAnimatedJointComponent *j : joints) {
//		
//		UStaticMeshComponent *sm = Cast<UStaticMeshComponent>(j->GetChildComponent(0)->GetChildComponent(0));
//
//		if (!sm) continue;
//
//		FString mesh_name;
//		sm->GetStaticMesh()->GetName(mesh_name);
//
//		//FTransform trans = sm->GetRelativeTransform(); //sm->GetComponentTransform(); // sm->GetRelativeTransform();
//		FTransform mesh_transform = sm->GetComponentTransform();
//		mesh_transform.SetToRelativeTransform(j->GetComponentTransform());
//		mesh_transform.SetLocation(FVector::ZeroVector);
//		//mesh_transform.SetScale3D(mesh_transform.GetScale3D() * 100.0f);
//
//		yocto::gltf_node mesh_node;
//		mesh_node.name = std::string(TCHAR_TO_UTF8(*mesh_name));
//		mesh_node.msh = scene->meshes[1]; //scene->meshes.front();
//		UnrealTransformToYoctoNode(mesh_transform, mesh_node, useMatrixTransforms, lhsToRhsConversion, autoScale);
//
//		mesh_nodes.Add(mesh_node);
//	}
//
//	// add meshes to joints
//	for (int i = 0; i < mesh_nodes.Num(); ++i) {
//		joint_nodes[i].children.push_back(&mesh_nodes[i]);
//	}
//
//	// define exported scene
//	yocto::gltf_scene my_scene;
//	my_scene.name = "My Scene Rocks 12";
//
//	// add joint nodes to scene
//	for (int i = 0; i < joint_nodes.Num(); ++i) {
//		scene->nodes.push_back(&joint_nodes[i]);
//		//my_scene.nodes.push_back(&joint_nodes[i]);
//	}
//	// add mesh nodes to scene
//	for (int i = 0; i < mesh_nodes.Num(); ++i) {
//		scene->nodes.push_back(&mesh_nodes[i]);
//		//my_scene.nodes.push_back(&mesh_nodes[i]);
//	}
//
//	if (&joint_nodes[0] != nullptr) my_scene.nodes.push_back(&joint_nodes[0]);
//
//	scene->scenes.push_back(&my_scene);
//
//	//yocto::add_scene(scene);
//	//yocto::add_nodes(scene);
//	//yocto::add_names(scene);
//	//yocto::add_default_cameras(scene);
//
//	yocto::update_node_hierarchy(scene);
//	yocto::update_transforms(scene);
//
//	yocto::save_scenes("c:/dm/gltf/my_scene.gltf", "my_scene.bin", scene, true, true);
//	
//	int numberOfNodes = scene->nodes.size();
//	FString nodesString = "Number of nodes: ";
//	nodesString.AppendInt(numberOfNodes);
//
//	//if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, nodesString);
//
//	// func: nodes to scene graph -> input list of joint nodes, output: ordered scenegraph list
//
//	// serialize node structure:
//	// - flat hierarchy (false: each joint has child node with mesh)
//	// - skinned
//	// - node hierarchy
//	// - node name
//	// - node mesh reference
//	// - node translation
//	// - node scale (depends if joint or mesh is scaled)
//	// - 
//
//	
//
//}
/*
void USerializerComponent::Dump()
{

	bool useMatrixTransforms = false;
	bool lhsToRhsConversion = true;
	bool autoScale = true;
	bool attachDebugCoordinateMesh = false;

	// creates the gltf scene, which holds all the data and gets serialized
	//yocto::gltf_scene_group *scene = new yocto::gltf_scene_group;
	yocto::scene *scene = new yocto::scene;

	// setup and add mesh nodes
	//yocto::gltf_scene_group *mesh_group;
	yocto::scene *mesh_group;
	mesh_group = yocto::load_scene("C:/dm/gltf/Meshes.gltf");
	// load meshes into main main scene file
	scene->shapes.insert(scene->shapes.end(), mesh_group->shapes.begin(), mesh_group->shapes.end());

	AActor *baseActor = this->GetOwner();
	USceneComponent *baseRootComponent = this->GetOwner()->GetRootComponent();

	TArray<UAnimatedJointComponent *> joints;
	baseActor->GetComponents<UAnimatedJointComponent>(joints);

	//TArray<yocto::gltf_node> joint_nodes;
	TArray<yocto::node> joint_nodes;

	// setup joint nodes, and add to node list
	for (UAnimatedJointComponent *j : joints) {

		//yocto::gltf_node node;
		yocto::node my_node;
		FTransform trans = j->GetComponentTransform();

		trans.SetScale3D(FVector::OneVector);

		FString name = j->GetReadableName();

		my_node.name = std::string(TCHAR_TO_UTF8(*name));
		UnrealTransformToYoctoNode(trans, my_node, useMatrixTransforms, lhsToRhsConversion, autoScale);

		if (attachDebugCoordinateMesh) {
			//node.msh = scene->meshes.back();
			my_node.ist->shp = scene->shapes.back();
		}

		joint_nodes.Add(my_node);
	}

	// add children nodes
	for (int i = 0; i < joint_nodes.Num(); ++i) {

		// each joint_node has a corresponding ue4 AnimatedJoint object, which can be accessed with the runner variable
		UAnimatedJointComponent *parent_joint = joints[i];

		TArray<USceneComponent *> Children;
		parent_joint->GetChildren(Children);

		for (USceneComponent * sc : Children) {

			UAnimatedJointComponent *child_joint = Cast<UAnimatedJointComponent>(sc);

			if (child_joint != nullptr) {

				int child_index = joints.Find(child_joint);

				if (child_index != INDEX_NONE) {
					// calculate relative transform and update node transform
					FTransform parent_transform = parent_joint->GetComponentTransform();
					FTransform child_transform = child_joint->GetComponentTransform();
					child_transform.SetToRelativeTransform(parent_transform);
					child_transform.SetScale3D(FVector::OneVector);
					UnrealTransformToYoctoNode(child_transform, joint_nodes[child_index], useMatrixTransforms, lhsToRhsConversion, autoScale);

					// add child to list
					joint_nodes[i].children.push_back(&joint_nodes[child_index]);
				}

			}
		}
	}
	// ========================================================================


	//TArray<yocto::gltf_node> mesh_nodes;
	TArray<yocto::node> mesh_nodes;

	for (UAnimatedJointComponent *j : joints) {

		UStaticMeshComponent *sm = Cast<UStaticMeshComponent>(j->GetChildComponent(0)->GetChildComponent(0));

		if (!sm) continue;

		FString mesh_name;
		sm->GetStaticMesh()->GetName(mesh_name);

		//FTransform trans = sm->GetRelativeTransform(); //sm->GetComponentTransform(); // sm->GetRelativeTransform();
		FTransform mesh_transform = sm->GetComponentTransform();
		mesh_transform.SetToRelativeTransform(j->GetComponentTransform());
		mesh_transform.SetLocation(FVector::ZeroVector);
		//mesh_transform.SetScale3D(mesh_transform.GetScale3D() * 100.0f);

		//yocto::gltf_node mesh_node;
		yocto::node mesh_node;
		mesh_node.name = std::string(TCHAR_TO_UTF8(*mesh_name));
		mesh_node.ist->shp = scene->shapes[1]; //scene->meshes.front();
		UnrealTransformToYoctoNode(mesh_transform, mesh_node, useMatrixTransforms, lhsToRhsConversion, autoScale);

		mesh_nodes.Add(mesh_node);
	}

	// add meshes to joints
	for (int i = 0; i < mesh_nodes.Num(); ++i) {
		joint_nodes[i].children.push_back(&mesh_nodes[i]);
	}

	// define exported scene
	//yocto::gltf_scene my_scene;
	yocto::scene my_scene;
	my_scene.name = "My Scene Rocks 12";

	// add joint nodes to scene
	for (int i = 0; i < joint_nodes.Num(); ++i) {
		scene->nodes.push_back(&joint_nodes[i]);
		//my_scene.nodes.push_back(&joint_nodes[i]);
	}
	// add mesh nodes to scene
	for (int i = 0; i < mesh_nodes.Num(); ++i) {
		scene->nodes.push_back(&mesh_nodes[i]);
		//my_scene.nodes.push_back(&mesh_nodes[i]);
	}

	if (&joint_nodes[0] != nullptr) my_scene.nodes.push_back(&joint_nodes[0]);

	//scene->scenes.push_back(&my_scene);
	//yocto::merge_into(scene, &my_scene);
	

	//yocto::add_scene(scene);
	//yocto::add_nodes(scene);
	//yocto::add_names(scene);
	//yocto::add_default_cameras(scene);

	//yocto::update_node_hierarchy(scene);
	//yocto::update_transforms(scene);
	yocto::update_transforms(scene);

	//yocto::save_scenes("c:/dm/gltf/my_scene.gltf", "my_scene.bin", scene, true, true);
	yocto::save_scene("C:/dm/gltf/my_new_scene.gltf", scene, true, true);

	int numberOfNodes = scene->nodes.size();
	FString nodesString = "Number of nodes: ";
	nodesString.AppendInt(numberOfNodes);

	//if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, nodesString);

	// func: nodes to scene graph -> input list of joint nodes, output: ordered scenegraph list

	// serialize node structure:
	// - flat hierarchy (false: each joint has child node with mesh)
	// - skinned
	// - node hierarchy
	// - node name
	// - node mesh reference
	// - node translation
	// - node scale (depends if joint or mesh is scaled)
	// - 



}
//
void USerializerComponent::Dump2()
{
//
//	
//	yocto::gltf_scene_group *scene = new yocto::gltf_scene_group;
//
//	std::vector<yocto::gltf_node *> nodes;
//	// yocto nodes
//	yocto::gltf_node baseNode;
//	yocto::gltf_node firstChildNode;
//	yocto::gltf_node secondChildNode;
//
//	// unreal engine nodes
//	yocto::gltf_node ueBaseNode;
//	yocto::gltf_node ueFirstChildNode;
//	yocto::gltf_node ueSecondChildNode;
//
//	// ue4-to-yocto nodes
//	yocto::gltf_node ueYoctoBaseNode;
//	yocto::gltf_node ueYoctoFirstChildNode;
//	yocto::gltf_node ueYoctoSecondChildNode;
//
//	// setup and add mesh nodes
//	yocto::gltf_scene_group *mesh_group;
//	mesh_group = yocto::load_scenes("c:/dm/gltf/base.gltf", false, true);
//
//	// load meshes into main main scene file
//	scene->meshes.insert(scene->meshes.end(), mesh_group->meshes.begin(), mesh_group->meshes.end());
//
//	yocto::quat4f rot = { 0.2, 0.5, 0.1, 0.3 };
//	rot = yocto::normalize(rot);
//
//	///////////////////////////////////////////////////////////////////////////
//	// YOCTO nodes initialization
//
//	baseNode.name = "yocto_base_node";
//	baseNode.scale = { 1.0, 1.0, 1.0 };
//	baseNode.translation = { 1.0, 0.0, 0.0 };
//	baseNode.rotation = { 0.0, 0.0, 0.0, 1.0 };
//	//baseNode.rotation = rot;
//	baseNode.msh = scene->meshes[1];
//
//	firstChildNode.name = "yocto_firstBase_node";
//	firstChildNode.scale = { 1.0, 1.0, 1.0 };
//	firstChildNode.translation = { 0.0, 1.0, 0.0 };
//	baseNode.children.push_back(&firstChildNode);
//
//	rot = { 0.2, 0.5, 0.1, 0.3 };
//	rot = yocto::normalize(rot);
//	secondChildNode.name = "yocto_secondBase_withMesh";
//	//secondBaseNode.scale = { 0.5, 10.0, 3.0 };
//	secondChildNode.translation = { 0.0, 0.0, 1.0 };
//	//secondBaseNode.rotation = rot;
//	secondChildNode.msh = scene->meshes[4];
//	firstChildNode.children.push_back(&secondChildNode);
//	
//	///////////////////////////////////////////////////////////////////////////
//	// Unreal Engine Nodes
//
//	bool useMatrixTransforms = true;
//
//	FTransform ueBaseTransform;
//	ueBaseTransform.SetScale3D(FVector(1));
//	ueBaseTransform.SetTranslation(FVector(1.0, 0.0, 0.0));
//	ueBaseTransform.SetRotation(FQuat::Identity);
//
//	UnrealTransformToYoctoNode(ueBaseTransform, ueBaseNode, useMatrixTransforms);
//	ueBaseNode.name = "ue_base_node";
//	ueBaseNode.msh = scene->meshes[0];
//
//	//////
//
//	ueBaseTransform.SetScale3D(FVector(1));
//	ueBaseTransform.SetTranslation(FVector(0.0, 1.0, 0.0));
//	ueBaseTransform.SetRotation(FQuat::Identity);
//
//	UnrealTransformToYoctoNode(ueBaseTransform, ueFirstChildNode, useMatrixTransforms);
//	ueFirstChildNode.name = "ue_firstBase_node";
//	ueBaseNode.children.push_back(&ueFirstChildNode);
//
//	//////
//
//	// ueBaseTransform.SetScale3D(FVector(0.5, 10.0, 3.0));
//	ueBaseTransform.SetTranslation(FVector(0.0, 0.0, 1.0));
//	ueBaseTransform.SetRotation(FQuat::Identity);
//
//	UnrealTransformToYoctoNode(ueBaseTransform, ueSecondChildNode, useMatrixTransforms);
//	ueSecondChildNode.name = "ue_secondBase_withMesh";
//	ueSecondChildNode.msh = scene->meshes[2];
//	ueFirstChildNode.children.push_back(&ueSecondChildNode);
//
//	///////////////////////////////////////////////////////////////////////////
//	// DM_RUNTIME_UNREAL to Yocto transformed nodes
//	ueYoctoBaseNode;
//	FTransform ueYoctoTransform;
//	ueYoctoTransform.SetScale3D(FVector(1.0f, 2.0f, 10.0f));
//	UnrealTransformToYoctoNode(ueYoctoTransform, ueYoctoBaseNode, false, true);
//	ueYoctoBaseNode.name = "UeToYoctoBase";
//	ueYoctoBaseNode.msh = scene->meshes[2];
//
//
//	///////////////////////////////////////////////////////////////////////////
//	// add nodes to scene
//	nodes.push_back(&baseNode);
//	nodes.push_back(&firstChildNode);
//	nodes.push_back(&secondChildNode);
//	nodes.push_back(&ueBaseNode);
//	nodes.push_back(&ueFirstChildNode);
//	nodes.push_back(&ueSecondChildNode);
//	nodes.push_back(&ueYoctoBaseNode);
//
//	for (yocto::gltf_node *node : nodes) {
//		scene->nodes.push_back(node);
//	}
//	// ========================================================================
//
//	// add missing info 
//	//yocto::add_scene(scene);
//	//yocto::add_nodes(scene);
//	//yocto::add_names(scene);
//	//yocto::add_default_cameras(scene);
//
//	// define exported scene
//	yocto::gltf_scene my_scene;
//	my_scene.name = "My YOCTO/DM_RUNTIME_UNREAL Test Scene 6";
//
//	// add joint nodes to scene
//	my_scene.nodes.push_back(&baseNode);
//	my_scene.nodes.push_back(&ueBaseNode);
//	my_scene.nodes.push_back(&ueYoctoBaseNode);
//
//	// add scenes to scene
//	scene->scenes.push_back(&my_scene);
//
//	yocto::update_node_hierarchy(scene);
//	yocto::update_transforms(scene);
//
//	yocto::save_scenes("c:/dm/gltf/my_test_scene.gltf", "my_test_scene.bin", scene, true, true);
//	
}
*/



// Copyright Alexander Demets

#pragma once

#include "dmaTool.h"

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "dmAppManager.generated.h"

// useful for:
// handedness
// application paths (import/export, medium/tiltbrush/...)
// device + settings
// current mode (world/skeleton/builder/...)
// selections?
// online mode
// license stuff
// 

struct dmaProperties {
	enum struct dmaHandedness { Left, Right } Handedness{ dmaHandedness::Right };
	enum struct dmaMode { Settings, Layouting, Skeleton, Pose, Editing } Mode{ dmaMode::Layouting };
	
	FString ConfigFile{};
	FString ExternalContentPath{};
	FString InternalContentPath{};

};

struct dmaState {
	//enum struct dmaHandedness { Left, Right } Handedness;
	//enum struct dmaMode { Settings, Layouting, Skeleton, Pose, Editing } _Mode;
	dmaProperties Properties;
	dmaProperties GetProperties() { return Properties; };
	FString GetExternalContentPath() { return Properties.ExternalContentPath; };
	FString GetInternalContentPath() { return Properties.InternalContentPath; };

	AdmaTool* GetMainTool() { return nullptr; };
	AdmaTool* GetLeftTool() { return nullptr; };
	AdmaTool* GetRightTool() { return nullptr; };
	
	
	//FString _ExternalContentPath{};
	//FString _ConfigFile{};
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DANCINGMESHESAPP_API UdmAppManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UdmAppManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	bool LoadConfig(const FString& Path) { return false; }

	FString GetPathFromGroup(const FString& Group, const FString& File) { return FString(); }
	void GetHandedness() { return; }
	void GetLeftHandMode() { return; } // controller, hand, knuckles, none
	void GetRightHandMode() { return; }
	void GetDevice() { return; }
	void GetLicenseInfo() { return; }

	void GetSelection() { return; }
	void GetEditMode() { return; } // world, object, skeleton, ..
	void GetApplicationMode() { return; } // online, offline, lobby, local, ...
		
};

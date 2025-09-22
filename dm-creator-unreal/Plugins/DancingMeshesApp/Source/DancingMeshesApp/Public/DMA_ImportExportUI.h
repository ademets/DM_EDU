// Copyright by Alexander Demets

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DMA_ImportExportUI.generated.h"

USTRUCT(BlueprintType)
struct FGLTFImportSettings
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	FString FilePath;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bImportAnimations = true;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bImportMaterials = true;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bImportTextures = true;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bImportSkeletons = true;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bImportMeshes = true;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	float ScaleFactor = 1.0f;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bGenerateLightmapUVs = false;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bRecomputeNormals = false;

	UPROPERTY(BlueprintReadWrite, Category = "GLTF Import")
	bool bRecomputeTangents = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGLTFImportRequested, const FGLTFImportSettings&, ImportSettings);



UCLASS()
class DANCINGMESHESAPP_API ADMA_ImportExportUI : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADMA_ImportExportUI();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	// Delegate that Blueprints can bind to when import is requested
	UPROPERTY(BlueprintAssignable, Category = "GLTF Import")
	FOnGLTFImportRequested OnGLTFImportRequested;

	// Blueprint callable functions
	UFUNCTION(BlueprintCallable, Category = "GLTF Import")
	void ShowImportWindow();

	UFUNCTION(BlueprintCallable, Category = "GLTF Import")
	void HideImportWindow();

	UFUNCTION(BlueprintCallable, Category = "GLTF Import")
	void ToggleImportWindow();

	UFUNCTION(BlueprintPure, Category = "GLTF Import")
	bool IsImportWindowVisible() const { return bShowImportWindow; }

private:
	// GLTF Import Settings
	FGLTFImportSettings ImportSettings;

	// UI state variables
	bool bShowImportWindow = true;
	FString CurrentFilePath;

	// Import functionality
	void ImportGLTFFile();
	void OpenFileDialog();
};

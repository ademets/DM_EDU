// Copyright by Alexander Demets

#include "DMA_ImportExportUI.h"
#include "CoreMinimal.h"
#include "ImGui.h"
#include "Misc/Paths.h"
#include "Engine/World.h"
#include <string>
#include <cstring>

// Sets default values
ADMA_ImportExportUI::ADMA_ImportExportUI()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADMA_ImportExportUI::BeginPlay()
{
	Super::BeginPlay();

	// Initialize the file path with default settings
	CurrentFilePath = FPaths::ProjectDir() + TEXT("Content/Data/import/test/link_gltf/scene.gltf");
}

// Called every frame
void ADMA_ImportExportUI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Show the GLTF Import Window
	if (bShowImportWindow)
	{
		ImGui::Begin("GLTF Importer", &bShowImportWindow, ImGuiWindowFlags_AlwaysAutoResize);

		ImGui::Text("Import GLTF File");
		ImGui::Separator();

		// File Path Section
		ImGui::Text("File Path:");
		ImGui::SameLine();
		if (ImGui::Button("Browse..."))
		{
			OpenFileDialog();
		}

		// Use a fixed-size char buffer for ImGui
		static char FilePathBuffer[512];
		static bool bInitialized = false;

		if (!bInitialized)
		{
			// Initialize buffer with current file path
			const char* UTF8Path = TCHAR_TO_UTF8(*CurrentFilePath);
			strncpy(FilePathBuffer, UTF8Path, sizeof(FilePathBuffer) - 1);
			FilePathBuffer[sizeof(FilePathBuffer) - 1] = '\0';
			CurrentFilePath = FString(UTF8_TO_TCHAR(FilePathBuffer));
			ImportSettings.FilePath = CurrentFilePath;
			bInitialized = true;
		}

		if (ImGui::InputText("##FilePath", FilePathBuffer, sizeof(FilePathBuffer)))
		{
			CurrentFilePath = FString(UTF8_TO_TCHAR(FilePathBuffer));
			ImportSettings.FilePath = CurrentFilePath;
		}

		ImGui::Separator();

		// Import Options
		ImGui::Text("Import Options:");
		ImGui::Checkbox("Import Meshes", &ImportSettings.bImportMeshes);
		ImGui::Checkbox("Import Materials", &ImportSettings.bImportMaterials);
		ImGui::Checkbox("Import Textures", &ImportSettings.bImportTextures);
		ImGui::Checkbox("Import Animations", &ImportSettings.bImportAnimations);
		ImGui::Checkbox("Import Skeletons", &ImportSettings.bImportSkeletons);

		ImGui::Separator();

		// Advanced Options
		if (ImGui::CollapsingHeader("Advanced Options"))
		{
			ImGui::SliderFloat("Scale Factor", &ImportSettings.ScaleFactor, 0.01f, 100.0f, "%.2f");
			ImGui::Checkbox("Generate Lightmap UVs", &ImportSettings.bGenerateLightmapUVs);
			ImGui::Checkbox("Recompute Normals", &ImportSettings.bRecomputeNormals);
			ImGui::Checkbox("Recompute Tangents", &ImportSettings.bRecomputeTangents);
		}

		ImGui::Separator();

		// Import Button
		if (ImGui::Button("Import GLTF", ImVec2(120, 0)))
		{
			ImportGLTFFile();
		}

		ImGui::SameLine();
		if (ImGui::Button("Close", ImVec2(80, 0)))
		{
			bShowImportWindow = false;
		}

		ImGui::End();
	}
}

void ADMA_ImportExportUI::ImportGLTFFile()
{
	if (ImportSettings.FilePath.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("No file path specified for GLTF import"));
		return;
	}

	// Check if file exists
	if (!FPaths::FileExists(ImportSettings.FilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("GLTF file does not exist: %s"), *ImportSettings.FilePath);
		return;
	}

	// Log the import settings
	UE_LOG(LogTemp, Log, TEXT("Importing GLTF file: %s"), *ImportSettings.FilePath);
	UE_LOG(LogTemp, Log, TEXT("Import Settings:"));
	UE_LOG(LogTemp, Log, TEXT("  - Meshes: %s"), ImportSettings.bImportMeshes ? TEXT("Yes") : TEXT("No"));
	UE_LOG(LogTemp, Log, TEXT("  - Materials: %s"), ImportSettings.bImportMaterials ? TEXT("Yes") : TEXT("No"));
	UE_LOG(LogTemp, Log, TEXT("  - Textures: %s"), ImportSettings.bImportTextures ? TEXT("Yes") : TEXT("No"));
	UE_LOG(LogTemp, Log, TEXT("  - Animations: %s"), ImportSettings.bImportAnimations ? TEXT("Yes") : TEXT("No"));
	UE_LOG(LogTemp, Log, TEXT("  - Skeletons: %s"), ImportSettings.bImportSkeletons ? TEXT("Yes") : TEXT("No"));
	UE_LOG(LogTemp, Log, TEXT("  - Scale Factor: %.2f"), ImportSettings.ScaleFactor);

	// Broadcast the import request to any bound Blueprints
	OnGLTFImportRequested.Broadcast(ImportSettings);

	UE_LOG(LogTemp, Log, TEXT("GLTF import request broadcasted to Blueprints"));
}

void ADMA_ImportExportUI::OpenFileDialog()
{
	// TODO: Implement file dialog using appropriate UE4.27 APIs
	// For now, this is disabled due to DesktopPlatform header issues
	UE_LOG(LogTemp, Log, TEXT("File dialog not yet implemented"));
}

void ADMA_ImportExportUI::ShowImportWindow()
{
	bShowImportWindow = true;
}

void ADMA_ImportExportUI::HideImportWindow()
{
	bShowImportWindow = false;
}

void ADMA_ImportExportUI::ToggleImportWindow()
{
	bShowImportWindow = !bShowImportWindow;
}
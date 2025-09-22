// Fill out your copyright notice in the Description page of Project Settings.

#include "DancingMeshesFunctionLibrary.h"



FTransform UDancingMeshesFunctionLibrary::BetterRotation() {
	FTransform t;
	return t;
}

FTransform UDancingMeshesFunctionLibrary::ConvertTransformToRelativeFixed(FTransform Transform, FTransform ParentTransform) {
	return Transform.GetRelativeTransform(ParentTransform);
}

FRotator UDancingMeshesFunctionLibrary::FindBetweenV(FVector from, FVector to) {
	//return FQuat::FindBetweenVectors(from, to).Rotator();
	//return FQuat::FindBetweenNormals(from, to).Rotator();
	return FQuat::FindBetween(from, to).Rotator();
}

int UDancingMeshesFunctionLibrary::TruncateThroughRange(int min, int max, int current, int incrementBy)
{
	int value = current + incrementBy;

	if (value < min) {
		do {
			value = value + ((max + 1) - min);
		} while (value < min);
	}
	else if (value > max) {
		do {
			value = value - ((max + 1) - min);
		} while (value > max);
	}

	return value;
}

#include "Misc/LocalTimestampDirectoryVisitor.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "HAL/PlatformFilemanager.h"

void UDancingMeshesFunctionLibrary::CopyAllAssetsToExternal(FString InDirectory)
{
#if PLATFORM_ANDROID
	// only do this on Android
	extern FString GExternalFilePath;
	FString DirectoryPath = FPaths::ProjectContentDir() / InDirectory;
	IFileManager* FileManager = &IFileManager::Get();

	//UE_LOG(LogTemp, Warning, TEXT("External Path: %s"), *GExternalFilePath);
	//UE_LOG(LogTemp, Warning, TEXT("InDirectory: %s"), *InDirectory);
	//UE_LOG(LogTemp, Warning, TEXT("DirectoryPath: %s"), *DirectoryPath);

	//UE_LOG(LogTemp, Warning, TEXT("ProjectContentDir: %s"), *FPaths::ProjectContentDir());
	//UE_LOG(LogTemp, Warning, TEXT("GameContentDir: %s"), *FPaths::GameContentDir());
	//UE_LOG(LogTemp, Warning, TEXT("EngineContentDir: %s"), *FPaths::EngineContentDir());

	//UE_LOG(LogTemp, Warning, TEXT("ProjectSavedDir: %s"), *FPaths::ProjectSavedDir());
	//UE_LOG(LogTemp, Warning, TEXT("GameSavedDir: %s"), *FPaths::GameSavedDir());
	//UE_LOG(LogTemp, Warning, TEXT("EngineSavedDir: %s"), *FPaths::EngineSavedDir());

	//UE_LOG(LogTemp, Warning, TEXT("RootDir: %s"), *FPaths::RootDir());

	// iterate over all the files in provided directory
	TArray<FString> directoriesToIgnoreAndNotRecurse;
	FLocalTimestampDirectoryVisitor Visitor(FPlatformFileManager::Get().GetPlatformFile(), directoriesToIgnoreAndNotRecurse, directoriesToIgnoreAndNotRecurse, false);
	FileManager->IterateDirectory(*DirectoryPath, Visitor);

	for (TMap<FString, FDateTime>::TIterator TimestampIt(Visitor.FileTimes); TimestampIt; ++TimestampIt)
	{
		// read the file contents and write it if successful to external path
		TArray<uint8> MemFile;
		const FString SourceFilename = TimestampIt.Key();
		if (FFileHelper::LoadFileToArray(MemFile, *SourceFilename, 0))
		{
			FString FinalSourceFilename = FPaths::RootDir() / SourceFilename;
			FPaths::MakePathRelativeTo(FinalSourceFilename, *FPaths::ProjectContentDir());
			FString DestFilename = GExternalFilePath / FinalSourceFilename;
			FFileHelper::SaveArrayToFile(MemFile, *DestFilename);
		}
	}
#endif
}

FString UDancingMeshesFunctionLibrary::ExternalContentPath()
{
	FString PathToNonPackedFiles;
#if PLATFORM_ANDROID
	extern FString GExternalFilePath;
	PathToNonPackedFiles = GExternalFilePath;
#else
	PathToNonPackedFiles = FPaths::ProjectContentDir();
#endif
	return PathToNonPackedFiles;
}
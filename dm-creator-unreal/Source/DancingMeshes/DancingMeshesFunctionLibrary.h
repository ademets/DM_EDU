// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "DancingMeshesFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class DANCINGMESHES_API UDancingMeshesFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	static FTransform BetterRotation();

	UFUNCTION(BlueprintPure, Category = "DancingMeshes")
	static FTransform ConvertTransformToRelativeFixed(FTransform Transform, FTransform ParentTransform); // const keyword makes function 'pure' ;)

	UFUNCTION(BlueprintPure, Category = "DancingMeshes")
	static FRotator FindBetweenV(FVector from, FVector to);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes")
	static int TruncateThroughRange(int min, int max, int current, int incrementBy);

	UFUNCTION(BlueprintCallable, Category = "DancingMeshes|IO")
	static void CopyAllAssetsToExternal(FString InDirectory);
	
	UFUNCTION(BlueprintPure, Category = "DancingMeshes|IO")
	static FString ExternalContentPath();
	
};

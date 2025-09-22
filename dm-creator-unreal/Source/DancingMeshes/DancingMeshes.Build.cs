// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class DancingMeshes : ModuleRules
{
    public DancingMeshes(ReadOnlyTargetRules Target) : base(Target)
	{
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        //PCHUsage = PCHUsageMode.NoSharedPCHs;
        //PrivatePCHHeaderFile = "DancingMeshes_PCH.h";
        //CppStandard = CppStandardVersion.Cpp17;
        //PrecompileForTargets = PrecompileTargetsType.Any;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "DancingMeshesApp", "DancingMeshesCore" });

		PrivateDependencyModuleNames.AddRange(new string[] { "Json", "JsonUtilities", "HTTP" });

        //bUseRTTI = true;
        //UEBuildConfiguration.bForceEnableRTTI = true;
        bEnableExceptions = true;
       
        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}

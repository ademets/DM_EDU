// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class DancingMeshesEditorTarget : TargetRules
{
    public DancingMeshesEditorTarget(TargetInfo Target) : base(Target)
	{
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V2;

        ExtraModuleNames.AddRange( new string[] { "DancingMeshes" } );

        //CppStandard = CppStandardVersion.Cpp17;
        //AdditionalCompilerArguments = "/Gw";
        //AdditionalLinkerArguments = "/FUNCTIONPADMIN /Gw";
    }
}

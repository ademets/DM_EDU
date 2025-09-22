// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class DancingMeshesTarget : TargetRules
{
    public DancingMeshesTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V2;

        ExtraModuleNames.AddRange( new string[] { "DancingMeshes" } );


        //BuildEnvironment = TargetBuildEnvironment.Unique;
        //bForceEnableRTTI = true;
        //bForceEnableExceptions = true;
        //CppStandard = CppStandardVersion.Cpp17;

        //CppStandard = CppStandardVersion.Cpp14;
        //CppStandard = CppStandardVersion.Cpp14;
        //CppStandard = CppStandardVersion.Latest;

        //AdditionalCompilerArguments = "/Gw";
        //AdditionalLinkerArguments = "/FUNCTIONPADMIN";
        //AdditionalLinkerArguments = "/FUNCTIONPADMIN /Gw";
    }
}

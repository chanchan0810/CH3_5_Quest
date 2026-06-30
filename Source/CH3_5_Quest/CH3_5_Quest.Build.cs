// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CH3_5_Quest : ModuleRules
{
	public CH3_5_Quest(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "UMG" });
	}
}

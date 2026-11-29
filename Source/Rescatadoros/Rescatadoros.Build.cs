// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Rescatadoros : ModuleRules
{
	public Rescatadoros(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});
	}
}

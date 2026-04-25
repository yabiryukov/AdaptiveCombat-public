// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AdaptiveCombat : ModuleRules
{
	public AdaptiveCombat(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"Niagara"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"AdaptiveCombat",
			"AdaptiveCombat/Variant_Platforming",
			"AdaptiveCombat/Variant_Platforming/Animation",
			"AdaptiveCombat/Variant_Combat",
			"AdaptiveCombat/Variant_Combat/AI",
			"AdaptiveCombat/Variant_Combat/Animation",
			"AdaptiveCombat/Variant_Combat/Gameplay",
			"AdaptiveCombat/Variant_Combat/Interfaces",
			"AdaptiveCombat/Variant_Combat/UI",
			"AdaptiveCombat/Variant_SideScrolling",
			"AdaptiveCombat/Variant_SideScrolling/AI",
			"AdaptiveCombat/Variant_SideScrolling/Gameplay",
			"AdaptiveCombat/Variant_SideScrolling/Interfaces",
			"AdaptiveCombat/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

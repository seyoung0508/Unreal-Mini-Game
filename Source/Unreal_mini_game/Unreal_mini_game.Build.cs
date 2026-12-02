// Copyright Epic Games, Inc. All Rights Reserved.

using System.IO;
using UnrealBuildTool;

public class Unreal_mini_game : ModuleRules
{
	public Unreal_mini_game(ReadOnlyTargetRules Target) : base(Target)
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
			"SlateCore",
			// --- SummonArena ---
			"Json",              // JSON 파싱
			"JsonUtilities",     // FJsonObjectConverter (JSON <-> USTRUCT)
			"DeveloperSettings"  // USASettings (Project Settings > Game > Summon Arena)
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Unreal_mini_game",
			"Unreal_mini_game/Variant_Platforming",
			"Unreal_mini_game/Variant_Platforming/Animation",
			"Unreal_mini_game/Variant_Combat",
			"Unreal_mini_game/Variant_Combat/AI",
			"Unreal_mini_game/Variant_Combat/Animation",
			"Unreal_mini_game/Variant_Combat/Gameplay",
			"Unreal_mini_game/Variant_Combat/Interfaces",
			"Unreal_mini_game/Variant_Combat/UI",
			"Unreal_mini_game/Variant_SideScrolling",
			"Unreal_mini_game/Variant_SideScrolling/AI",
			"Unreal_mini_game/Variant_SideScrolling/Gameplay",
			"Unreal_mini_game/Variant_SideScrolling/Interfaces",
			"Unreal_mini_game/Variant_SideScrolling/UI"
		});

		// SummonArena: "SummonArena/Core/SATypes.h" 처럼 모듈 루트 기준으로 include
		PublicIncludePaths.Add(ModuleDirectory);

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

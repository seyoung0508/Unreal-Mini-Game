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
			"Json",
			"JsonUtilities",
			"DeveloperSettings"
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

		PublicIncludePaths.Add(ModuleDirectory);

	}
}

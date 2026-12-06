#include "SummonArena/Core/SASettings.h"
#include "Misc/Paths.h"

USASettings::USASettings()
{
	StarterMonsterIds = { TEXT("pebble_golem"), TEXT("bubble_slime") };

	CommanderStats.MaxHealth = 900.f;
	CommanderStats.Attack = 75.f;
	CommanderStats.Defense = 35.f;
	CommanderStats.MoveSpeed = 600.f;
	CommanderStats.AttackRange = 1600.f;
	CommanderStats.AttackInterval = 0.3f;
	CommanderStats.CritChance = 0.15f;

	CommanderSkeletalMesh = FSoftObjectPath(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
	CommanderAnimClass = FSoftClassPath(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed.ABP_Unarmed_C"));
}

FString USASettings::ResolveContentPath(const FString& RelativePath)
{
	return FPaths::Combine(FPaths::ProjectContentDir(), RelativePath);
}

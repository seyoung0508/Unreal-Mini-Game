#include "SummonArena/Core/SASettings.h"
#include "Misc/Paths.h"

USASettings::USASettings()
{
	StarterMonsterIds = { TEXT("pebble_golem"), TEXT("bubble_slime") };

	CommanderStats.MaxHealth = 900.f;
	CommanderStats.Attack = 75.f;
	CommanderStats.Defense = 35.f;
	CommanderStats.MoveSpeed = 600.f;
	CommanderStats.AttackRange = 1600.f;   // 자동 조준 거리
	CommanderStats.AttackInterval = 0.3f;  // 사격 간격
	CommanderStats.CritChance = 0.15f;
}

FString USASettings::ResolveContentPath(const FString& RelativePath)
{
	return FPaths::Combine(FPaths::ProjectContentDir(), RelativePath);
}

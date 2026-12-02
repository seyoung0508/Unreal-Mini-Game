#include "SummonArena/Core/SASettings.h"
#include "Misc/Paths.h"

USASettings::USASettings()
{
	StarterMonsterIds = { TEXT("pebble_golem"), TEXT("bubble_slime") };
}

FString USASettings::ResolveContentPath(const FString& RelativePath)
{
	return FPaths::Combine(FPaths::ProjectContentDir(), RelativePath);
}

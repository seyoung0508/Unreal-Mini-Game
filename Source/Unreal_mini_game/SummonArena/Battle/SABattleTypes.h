#pragma once

#include "CoreMinimal.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"

class USAMonsterCatalog;
class USAEnemyCatalog;
class USASkillCatalog;
class USAAppearanceCatalog;
class USAItemCatalog;
class USAStrategyRegistrySubsystem;
class APlayerController;

struct FSABattleDependencies
{
	const USAMonsterCatalog* Monsters = nullptr;
	const USAEnemyCatalog* Enemies = nullptr;
	const USASkillCatalog* Skills = nullptr;
	const USAAppearanceCatalog* Appearances = nullptr;
	const USAItemCatalog* Items = nullptr;
	const USAStrategyRegistrySubsystem* Strategies = nullptr;

	TScriptInterface<ISAFxService> Fx;
	TScriptInterface<ISAFloatingTextService> Text;
	TScriptInterface<ISASpawnPointProvider> SpawnPoints;

	bool IsValid() const
	{
		return Monsters && Enemies && Skills && Appearances && Items && Strategies
			&& Fx.GetInterface() && Text.GetInterface() && SpawnPoints.GetInterface();
	}
};

struct FSABattleSetup
{
	int32 Stage = 1;
	TArray<FSAOwnedMonster> Team;
	APlayerController* PlayerController = nullptr;
};

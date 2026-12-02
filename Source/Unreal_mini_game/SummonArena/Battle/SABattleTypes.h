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

/**
 * 전투 세션이 필요로 하는 외부 의존성 묶음.
 * 조립 루트(GameMode)가 채워서 넘기며, 세션은 구체 서브시스템을 직접 찾지 않는다 (DIP).
 */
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

/** 전투 1회 설정 */
struct FSABattleSetup
{
	int32 Stage = 1;
	TArray<FSAOwnedMonster> Team;
	APlayerController* PlayerController = nullptr;
};

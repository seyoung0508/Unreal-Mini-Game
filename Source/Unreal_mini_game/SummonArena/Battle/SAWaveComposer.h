#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAWaveComposer.generated.h"

class USAEnemyCatalog;

struct FSAEnemySpawn
{
	FSAMonsterDefinition Definition;
	int32 Level = 1;
	bool bIsBoss = false;
};

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAWaveComposer : public UObject
{
	GENERATED_BODY()

public:
	virtual int32 GetWaveCount(int32 Stage) const PURE_VIRTUAL(USAWaveComposer::GetWaveCount, return 0;);
	virtual void BuildWave(int32 Stage, int32 WaveIndex, const USAEnemyCatalog& Enemies, FRandomStream& Rng, TArray<FSAEnemySpawn>& OutSpawns) const
		PURE_VIRTUAL(USAWaveComposer::BuildWave, );
};

UCLASS()
class UNREAL_MINI_GAME_API USAScalingWaveComposer : public USAWaveComposer
{
	GENERATED_BODY()

public:
	virtual int32 GetWaveCount(int32 Stage) const override;
	virtual void BuildWave(int32 Stage, int32 WaveIndex, const USAEnemyCatalog& Enemies, FRandomStream& Rng, TArray<FSAEnemySpawn>& OutSpawns) const override;
};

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

/** 웨이브 구성 전략 (추상): 고정 스테이지 데이터, 무한 모드 등으로 교체 가능 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAWaveComposer : public UObject
{
	GENERATED_BODY()

public:
	virtual int32 GetWaveCount(int32 Stage) const PURE_VIRTUAL(USAWaveComposer::GetWaveCount, return 0;);
	virtual void BuildWave(int32 Stage, int32 WaveIndex, const USAEnemyCatalog& Enemies, FRandomStream& Rng, TArray<FSAEnemySpawn>& OutSpawns) const
		PURE_VIRTUAL(USAWaveComposer::BuildWave, );
};

/**
 * 스케일링 규칙
 *   웨이브 수 = 3 (5 스테이지부터 4)
 *   적 수    = clamp(2 + wave + stage/2, 2, 8),  적 레벨 = stage + wave
 *   마지막 웨이브: 가장 튼튼한 적을 HP x4, ATK x1.6, 크기 x1.7 로 강화한 보스 추가
 */
UCLASS()
class UNREAL_MINI_GAME_API USAScalingWaveComposer : public USAWaveComposer
{
	GENERATED_BODY()

public:
	virtual int32 GetWaveCount(int32 Stage) const override;
	virtual void BuildWave(int32 Stage, int32 WaveIndex, const USAEnemyCatalog& Enemies, FRandomStream& Rng, TArray<FSAEnemySpawn>& OutSpawns) const override;
};

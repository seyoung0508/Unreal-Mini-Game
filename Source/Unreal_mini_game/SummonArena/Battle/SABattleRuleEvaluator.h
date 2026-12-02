#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SABattleRuleEvaluator.generated.h"

UENUM(BlueprintType)
enum class ESABattleOutcome : uint8
{
	Ongoing,
	Victory,
	Defeat
};

/** 판정에 필요한 전투 상태 스냅샷 */
struct FSABattleSnapshot
{
	bool bCommanderAlive = true;
	int32 AlliesAlive = 0;
	int32 EnemiesAlive = 0;
	int32 WavesSpawned = 0;
	int32 TotalWaves = 0;
	bool bWavePending = false;
};

/**
 * 승패 규칙 (추상). 규칙 변경(예: 시간 제한 모드)은 파생 클래스로 (OCP).
 * 기본: 지휘관 사망 또는 아군 몬스터 전멸 = 패배 / 모든 웨이브 클리어 = 승리
 */
UCLASS()
class UNREAL_MINI_GAME_API USABattleRuleEvaluator : public UObject
{
	GENERATED_BODY()

public:
	virtual ESABattleOutcome Evaluate(const FSABattleSnapshot& Snapshot) const;
};

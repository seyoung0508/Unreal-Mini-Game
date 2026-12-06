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

struct FSABattleSnapshot
{
	bool bCommanderAlive = true;
	int32 AlliesAlive = 0;
	int32 EnemiesAlive = 0;
	int32 WavesSpawned = 0;
	int32 TotalWaves = 0;
	bool bWavePending = false;
};

UCLASS()
class UNREAL_MINI_GAME_API USABattleRuleEvaluator : public UObject
{
	GENERATED_BODY()

public:
	virtual ESABattleOutcome Evaluate(const FSABattleSnapshot& Snapshot) const;
};

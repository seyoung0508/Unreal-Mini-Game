#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SABattleRewards.generated.h"

/** 전투 중 보너스 젬 누적(ISARewardSink) + 최종 보상 계산 */
UCLASS()
class UNREAL_MINI_GAME_API USABattleRewards : public UObject, public ISARewardSink
{
	GENERATED_BODY()

public:
	void Configure(int32 InVictoryBase, int32 InVictoryPerStage, int32 InDefeatReward);
	void Reset() { BonusGems = 0; }

	int32 GetBonusGems() const { return BonusGems; }
	/** 승리: 기본 + 스테이지 x 계수 + 보너스 / 패배: 위로금 + 보너스 */
	int32 CalculateReward(bool bVictory, int32 Stage) const;

	virtual void AddBonusGems(int32 Amount) override;

private:
	int32 BonusGems = 0;
	int32 VictoryBase = 300;
	int32 VictoryPerStage = 100;
	int32 DefeatReward = 50;
};

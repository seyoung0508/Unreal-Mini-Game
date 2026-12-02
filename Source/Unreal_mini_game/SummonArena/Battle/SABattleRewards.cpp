#include "SummonArena/Battle/SABattleRewards.h"

void USABattleRewards::Configure(int32 InVictoryBase, int32 InVictoryPerStage, int32 InDefeatReward)
{
	VictoryBase = FMath::Max(0, InVictoryBase);
	VictoryPerStage = FMath::Max(0, InVictoryPerStage);
	DefeatReward = FMath::Max(0, InDefeatReward);
}

int32 USABattleRewards::CalculateReward(bool bVictory, int32 Stage) const
{
	const int32 Base = bVictory ? VictoryBase + VictoryPerStage * FMath::Max(1, Stage) : DefeatReward;
	return Base + BonusGems;
}

void USABattleRewards::AddBonusGems(int32 Amount)
{
	BonusGems += FMath::Max(0, Amount);
}

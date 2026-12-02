#include "SummonArena/Battle/SABattleRuleEvaluator.h"

ESABattleOutcome USABattleRuleEvaluator::Evaluate(const FSABattleSnapshot& Snapshot) const
{
	if (!Snapshot.bCommanderAlive || Snapshot.AlliesAlive <= 0)
	{
		return ESABattleOutcome::Defeat;
	}
	const bool bAllWavesSpawned = Snapshot.TotalWaves > 0 && Snapshot.WavesSpawned >= Snapshot.TotalWaves;
	if (bAllWavesSpawned && !Snapshot.bWavePending && Snapshot.EnemiesAlive == 0)
	{
		return ESABattleOutcome::Victory;
	}
	return ESABattleOutcome::Ongoing;
}

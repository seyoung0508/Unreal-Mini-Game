#include "SummonArena/Battle/SAWaveComposer.h"
#include "SummonArena/Data/SAEnemyCatalog.h"

int32 USAScalingWaveComposer::GetWaveCount(int32 Stage) const
{
	return Stage >= 5 ? 4 : 3;
}

void USAScalingWaveComposer::BuildWave(int32 Stage, int32 WaveIndex, const USAEnemyCatalog& Enemies, FRandomStream& Rng, TArray<FSAEnemySpawn>& OutSpawns) const
{
	OutSpawns.Reset();
	const TArray<FSAMonsterDefinition>& Templates = Enemies.GetAllEnemies();
	if (Templates.Num() == 0)
	{
		return;
	}

	const int32 Count = FMath::Clamp(2 + WaveIndex + Stage / 2, 2, 8);
	const int32 Level = FMath::Max(1, Stage + WaveIndex);
	for (int32 Index = 0; Index < Count; ++Index)
	{
		FSAEnemySpawn Spawn;
		Spawn.Definition = Templates[Rng.RandRange(0, Templates.Num() - 1)];
		Spawn.Level = Level;
		OutSpawns.Add(Spawn);
	}

	if (WaveIndex == GetWaveCount(Stage) - 1)
	{
		const FSAMonsterDefinition* Toughest = &Templates[0];
		for (const FSAMonsterDefinition& Def : Templates)
		{
			if (Def.Stats.MaxHealth > Toughest->Stats.MaxHealth)
			{
				Toughest = &Def;
			}
		}
		FSAEnemySpawn Boss;
		Boss.Definition = *Toughest;
		Boss.Definition.Stats.MaxHealth *= 4.f;
		Boss.Definition.Stats.Attack *= 1.6f;
		Boss.Definition.BodyScale *= 1.7f;
		Boss.Level = Level + 1;
		Boss.bIsBoss = true;
		OutSpawns.Add(Boss);
	}
}

#include "SummonArena/Gacha/SAGachaRateTable.h"

void USAConfigGachaRates::Configure(const FSAGachaRateConfig& InConfig)
{
	Config = InConfig;
	Config.SSRRate = FMath::Clamp(Config.SSRRate, 0.f, 1.f);
	Config.SRRate = FMath::Clamp(Config.SRRate, 0.f, 1.f - Config.SSRRate);
	Config.HardPity = FMath::Max(1, Config.HardPity);
	Config.CostPerPull = FMath::Max(0, Config.CostPerPull);
	Config.GuaranteeBatchSize = FMath::Max(0, Config.GuaranteeBatchSize);
}

float USAConfigGachaRates::GetRate(ESARarity Rarity) const
{
	switch (Rarity)
	{
	case ESARarity::SSR: return Config.SSRRate;
	case ESARarity::SR:  return Config.SRRate;
	case ESARarity::R:
	default:             return FMath::Max(0.f, 1.f - Config.SSRRate - Config.SRRate);
	}
}

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAGachaRateTable.generated.h"

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAGachaRateTable : public UObject
{
	GENERATED_BODY()

public:
	virtual float GetRate(ESARarity Rarity) const PURE_VIRTUAL(USAGachaRateTable::GetRate, return 0.f;);
	virtual int32 GetHardPity() const PURE_VIRTUAL(USAGachaRateTable::GetHardPity, return 1;);
	virtual int32 GetCostPerPull() const PURE_VIRTUAL(USAGachaRateTable::GetCostPerPull, return 0;);
	virtual int32 GetGuaranteeBatchSize() const PURE_VIRTUAL(USAGachaRateTable::GetGuaranteeBatchSize, return 0;);
	virtual ESARarity GetGuaranteedMinRarity() const PURE_VIRTUAL(USAGachaRateTable::GetGuaranteedMinRarity, return ESARarity::R;);
};

UCLASS()
class UNREAL_MINI_GAME_API USAConfigGachaRates : public USAGachaRateTable
{
	GENERATED_BODY()

public:
	void Configure(const FSAGachaRateConfig& InConfig);
	const FSAGachaRateConfig& GetConfig() const { return Config; }

	virtual float GetRate(ESARarity Rarity) const override;
	virtual int32 GetHardPity() const override { return Config.HardPity; }
	virtual int32 GetCostPerPull() const override { return Config.CostPerPull; }
	virtual int32 GetGuaranteeBatchSize() const override { return Config.GuaranteeBatchSize; }
	virtual ESARarity GetGuaranteedMinRarity() const override { return Config.GuaranteedMinRarity; }

private:
	UPROPERTY()
	FSAGachaRateConfig Config;
};

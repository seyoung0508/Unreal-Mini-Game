#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAGachaRateTable.generated.h"

/**
 * 확률/비용 규칙 추상화.
 * 계약(LSP): SSR+SR+R 확률 합 = 1, HardPity >= 1, Cost >= 0.
 * 이벤트 배너, 테스트용 확률표 등은 파생 클래스로 추가한다 (OCP).
 */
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

/** FSAGachaRateConfig(설정 파일 값) 기반 구현. 잘못된 값은 계약에 맞게 보정한다. */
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

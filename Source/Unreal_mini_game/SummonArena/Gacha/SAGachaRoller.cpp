#include "SummonArena/Gacha/SAGachaRoller.h"
#include "SummonArena/Gacha/SAGachaRateTable.h"

void USAGachaRoller::Initialize(USAGachaRateTable* InRates)
{
	Rates = InRates;
}

ESARarity USAGachaRoller::RollSingle(FRandomStream& Rng, ESARarity MinRarity) const
{
	ESARarity Rolled = ESARarity::R;
	if (Rates)
	{
		const float Roll = Rng.FRand();
		const float SSR = Rates->GetRate(ESARarity::SSR);
		const float SR = Rates->GetRate(ESARarity::SR);
		if (Roll < SSR)
		{
			Rolled = ESARarity::SSR;
		}
		else if (Roll < SSR + SR)
		{
			Rolled = ESARarity::SR;
		}
	}
	return Rolled < MinRarity ? MinRarity : Rolled;
}

TArray<FSARarityRoll> USAGachaRoller::RollBatch(int32 Count, FSAPityState& InOutPity, FRandomStream& Rng) const
{
	TArray<FSARarityRoll> Rolls;
	if (!Rates || Count <= 0)
	{
		return Rolls;
	}
	Rolls.Reserve(Count);

	const int32 HardPity = FMath::Max(1, Rates->GetHardPity());
	const int32 BatchSize = Rates->GetGuaranteeBatchSize();
	const ESARarity GuaranteedRarity = Rates->GetGuaranteedMinRarity();
	bool bBatchHasGuaranteedRarity = false;

	for (int32 Index = 0; Index < Count; ++Index)
	{
		// N연 묶음 경계 계산 (Count 가 N 의 배수가 아니면 남은 부분은 보장 없음)
		const bool bBatchEnabled = BatchSize > 0;
		const int32 PositionInBatch = bBatchEnabled ? Index % BatchSize : 0;
		const bool bFullBatch = bBatchEnabled && (Index - PositionInBatch) + BatchSize <= Count;
		if (PositionInBatch == 0)
		{
			bBatchHasGuaranteedRarity = false;
		}

		InOutPity.PullsSinceSSR++;
		InOutPity.TotalPulls++;

		FSARarityRoll Roll;
		Roll.bHardPity = InOutPity.PullsSinceSSR >= HardPity;
		const bool bLastOfBatch = bFullBatch && PositionInBatch == BatchSize - 1;
		const bool bNeedGuarantee = bLastOfBatch && !bBatchHasGuaranteedRarity;

		if (Roll.bHardPity)
		{
			Roll.Rarity = ESARarity::SSR;
		}
		else
		{
			const ESARarity Natural = RollSingle(Rng, ESARarity::R);
			Roll.Rarity = bNeedGuarantee && Natural < GuaranteedRarity ? GuaranteedRarity : Natural;
			Roll.bBatchGuarantee = bNeedGuarantee && Natural < GuaranteedRarity;
		}

		if (Roll.Rarity == ESARarity::SSR)
		{
			InOutPity.PullsSinceSSR = 0;
		}
		if (Roll.Rarity >= GuaranteedRarity)
		{
			bBatchHasGuaranteedRarity = true;
		}
		Rolls.Add(Roll);
	}
	return Rolls;
}

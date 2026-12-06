#include "SummonArena/Gacha/SAGachaTransaction.h"
#include "SummonArena/Gacha/SAGachaPoolSelector.h"
#include "SummonArena/Gacha/SAGachaRateTable.h"
#include "SummonArena/Gacha/SAGachaRoller.h"
#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAMonsterRoster.h"
#include "SummonArena/Profile/SAPityTracker.h"

void USAGachaTransaction::Initialize(const FSAGachaDependencies& InDependencies)
{
	Wallet = InDependencies.Wallet;
	Roster = InDependencies.Roster;
	Pity = InDependencies.Pity;
	Roller = InDependencies.Roller;
	Selector = InDependencies.Selector;
	Rates = InDependencies.Rates;
}

int32 USAGachaTransaction::GetCost(int32 Count) const
{
	if (!Rates || Count <= 0)
	{
		return 0;
	}
	const int64 Cost = static_cast<int64>(Rates->GetCostPerPull()) * Count;
	return static_cast<int32>(FMath::Min<int64>(Cost, MAX_int32));
}

ESAGachaError USAGachaTransaction::Execute(int32 Count, FRandomStream& Rng, TArray<FSAGachaResult>& OutResults)
{
	OutResults.Reset();
	if (!Wallet || !Roster || !Pity || !Roller || !Selector || !Rates)
	{
		return ESAGachaError::NotInitialized;
	}
	if (Count <= 0 || Count > MaxPullsPerRequest)
	{
		return ESAGachaError::InvalidCount;
	}

	const int32 Cost = GetCost(Count);
	if (!Wallet->CanAfford(Cost))
	{
		return ESAGachaError::NotEnoughGems;
	}

	// 천장 복사본으로 먼저 계산해서 실패하면 아무것도 바뀌지 않게 했습니다.
	FSAPityState WorkingPity = Pity->GetState();
	const TArray<FSARarityRoll> Rolls = Roller->RollBatch(Count, WorkingPity, Rng);

	TArray<FSAGachaResult> Pending;
	Pending.Reserve(Rolls.Num());
	for (const FSARarityRoll& Roll : Rolls)
	{
		FSAGachaResult Result;
		if (!Selector->PickMonster(Roll.Rarity, Rng, Result.Id, Result.Rarity))
		{
			return ESAGachaError::PoolEmpty;
		}
		Result.bGuaranteed = Roll.bHardPity || Roll.bBatchGuarantee;
		Pending.Add(Result);
	}

	// 모두 성공했을 때만 보석, 천장, 보유 목록을 한 번에 반영했습니다.
	if (!Wallet->TrySpend(Cost))
	{
		return ESAGachaError::NotEnoughGems;
	}
	Pity->SetState(WorkingPity);
	for (FSAGachaResult& Result : Pending)
	{
		const FSARosterAddResult Added = Roster->AddMonster(Result.Id);
		Result.bIsNew = Added.bIsNew;
		Result.LevelAfter = Added.LevelAfter;
	}

	OutResults = MoveTemp(Pending);
	return ESAGachaError::None;
}

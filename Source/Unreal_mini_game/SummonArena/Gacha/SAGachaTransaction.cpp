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

	// 1) 계산 단계: 상태를 바꾸지 않는다 (천장은 복사본에서 진행)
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

	// 2) 커밋 단계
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

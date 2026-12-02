#pragma once

#include "CoreMinimal.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "SummonArena/Core/SATypes.h"
#include "SummonArena/Data/SABuiltInData.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Gacha/SAGachaPoolSelector.h"
#include "SummonArena/Gacha/SAGachaRateTable.h"
#include "SummonArena/Gacha/SAGachaRoller.h"
#include "SummonArena/Gacha/SAGachaTransaction.h"
#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAMonsterRoster.h"
#include "SummonArena/Profile/SAPityTracker.h"
#include "UObject/Package.h"
#include "UObject/StrongObjectPtr.h"

/** 테스트용 가챠 조립 (월드/서브시스템 없이) */
struct FSAGachaTestRig
{
	TStrongObjectPtr<USAJsonMonsterCatalog> Catalog;
	TStrongObjectPtr<USAConfigGachaRates> Rates;
	TStrongObjectPtr<USAGachaRoller> Roller;
	TStrongObjectPtr<USAUniformPoolSelector> Selector;
	TStrongObjectPtr<USACurrencyWallet> Wallet;
	TStrongObjectPtr<USAMonsterRoster> Roster;
	TStrongObjectPtr<USAPityTracker> Pity;
	TStrongObjectPtr<USAGachaTransaction> Transaction;

	explicit FSAGachaTestRig(const FSAGachaRateConfig& Config, int32 StartingGems = 100000)
	{
		UObject* Outer = GetTransientPackage();
		FString Error;

		Catalog.Reset(NewObject<USAJsonMonsterCatalog>(Outer));
		Catalog->LoadFromString(SABuiltInData::MonstersJson(), Error);

		Rates.Reset(NewObject<USAConfigGachaRates>(Outer));
		Rates->Configure(Config);

		Roller.Reset(NewObject<USAGachaRoller>(Outer));
		Roller->Initialize(Rates.Get());

		Selector.Reset(NewObject<USAUniformPoolSelector>(Outer));
		Selector->Initialize(Catalog.Get());

		Wallet.Reset(NewObject<USACurrencyWallet>(Outer));
		Wallet->SetGems(StartingGems);
		Roster.Reset(NewObject<USAMonsterRoster>(Outer));
		Roster->Initialize(10);
		Pity.Reset(NewObject<USAPityTracker>(Outer));

		FSAGachaDependencies Deps;
		Deps.Wallet = Wallet.Get();
		Deps.Roster = Roster.Get();
		Deps.Pity = Pity.Get();
		Deps.Roller = Roller.Get();
		Deps.Selector = Selector.Get();
		Deps.Rates = Rates.Get();
		Transaction.Reset(NewObject<USAGachaTransaction>(Outer));
		Transaction->Initialize(Deps);
	}

	/** SSR/SR 확률 0% -> 천장과 N연 보장만으로 높은 등급이 나오는지 결정적으로 검증 */
	static FSAGachaRateConfig ZeroRates(int32 HardPity = 50, int32 Batch = 10)
	{
		FSAGachaRateConfig Config;
		Config.SSRRate = 0.f;
		Config.SRRate = 0.f;
		Config.HardPity = HardPity;
		Config.GuaranteeBatchSize = Batch;
		Config.GuaranteedMinRarity = ESARarity::SR;
		Config.CostPerPull = 120;
		return Config;
	}
};

#endif // WITH_DEV_AUTOMATION_TESTS

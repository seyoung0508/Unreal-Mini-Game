// 실행: 에디터 Tools > Session Frontend > Automation > "SummonArena" 체크 > Start Tests
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "SummonArena/Tests/SATestHelpers.h"

namespace
{
	constexpr EAutomationTestFlags SAGachaTestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter;

	int32 CountRarity(const TArray<FSARarityRoll>& Rolls, ESARarity Rarity)
	{
		int32 Count = 0;
		for (const FSARarityRoll& Roll : Rolls)
		{
			Count += Roll.Rarity == Rarity ? 1 : 0;
		}
		return Count;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAGachaRateDistributionTest, "SummonArena.Gacha.RateDistribution", SAGachaTestFlags)
bool FSAGachaRateDistributionTest::RunTest(const FString& Parameters)
{
	FSAGachaRateConfig Config;          // 기본값: 3% / 18.5% / 78.5%
	Config.HardPity = 1000000;          // 천장/보장 비활성화 -> 순수 확률만 측정
	Config.GuaranteeBatchSize = 0;
	FSAGachaTestRig Rig(Config);

	constexpr int32 Samples = 200000;
	FSAPityState Pity;
	FRandomStream Rng(20261207);
	const TArray<FSARarityRoll> Rolls = Rig.Roller->RollBatch(Samples, Pity, Rng);

	const float SSR = static_cast<float>(CountRarity(Rolls, ESARarity::SSR)) / Samples;
	const float SR = static_cast<float>(CountRarity(Rolls, ESARarity::SR)) / Samples;
	const float R = static_cast<float>(CountRarity(Rolls, ESARarity::R)) / Samples;
	AddInfo(FString::Printf(TEXT("SSR %.4f / SR %.4f / R %.4f"), SSR, SR, R));

	TestTrue(TEXT("SSR ~ 3%"), FMath::IsNearlyEqual(SSR, 0.03f, 0.003f));
	TestTrue(TEXT("SR ~ 18.5%"), FMath::IsNearlyEqual(SR, 0.185f, 0.006f));
	TestTrue(TEXT("R ~ 78.5%"), FMath::IsNearlyEqual(R, 0.785f, 0.006f));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAGachaHardPityTest, "SummonArena.Gacha.HardPityAt50", SAGachaTestFlags)
bool FSAGachaHardPityTest::RunTest(const FString& Parameters)
{
	FSAGachaTestRig Rig(FSAGachaTestRig::ZeroRates(50, 0));
	FSAPityState Pity;
	FRandomStream Rng(1);

	const TArray<FSARarityRoll> First49 = Rig.Roller->RollBatch(49, Pity, Rng);
	TestEqual(TEXT("No SSR in first 49"), CountRarity(First49, ESARarity::SSR), 0);
	TestEqual(TEXT("Pity stack is 49"), Pity.PullsSinceSSR, 49);

	const TArray<FSARarityRoll> Fiftieth = Rig.Roller->RollBatch(1, Pity, Rng);
	TestTrue(TEXT("50th is SSR"), Fiftieth.Num() == 1 && Fiftieth[0].Rarity == ESARarity::SSR && Fiftieth[0].bHardPity);
	TestEqual(TEXT("Pity resets after SSR"), Pity.PullsSinceSSR, 0);
	TestEqual(TEXT("Total pulls counted"), Pity.TotalPulls, 50);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAGachaPityCarriesAcrossBatchesTest, "SummonArena.Gacha.PityCarriesAcrossBatches", SAGachaTestFlags)
bool FSAGachaPityCarriesAcrossBatchesTest::RunTest(const FString& Parameters)
{
	FSAGachaTestRig Rig(FSAGachaTestRig::ZeroRates(50, 10));
	FSAPityState Pity;
	FRandomStream Rng(2);

	for (int32 Batch = 0; Batch < 4; ++Batch)
	{
		Rig.Roller->RollBatch(10, Pity, Rng); // 40회 (SR 보장은 천장 스택을 리셋하지 않음)
	}
	TestEqual(TEXT("Stack 40 after four 10-pulls"), Pity.PullsSinceSSR, 40);

	const TArray<FSARarityRoll> Fifth = Rig.Roller->RollBatch(10, Pity, Rng);
	TestTrue(TEXT("Last pull of 5th 10-pull (50th) is SSR"), Fifth.Last().Rarity == ESARarity::SSR && Fifth.Last().bHardPity);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAGachaTenPullGuaranteeTest, "SummonArena.Gacha.TenPullGuaranteesSRPlus", SAGachaTestFlags)
bool FSAGachaTenPullGuaranteeTest::RunTest(const FString& Parameters)
{
	FSAGachaTestRig Rig(FSAGachaTestRig::ZeroRates(1000, 10));
	FSAPityState Pity;
	FRandomStream Rng(3);

	const TArray<FSARarityRoll> Ten = Rig.Roller->RollBatch(10, Pity, Rng);
	TestEqual(TEXT("10 rolls"), Ten.Num(), 10);
	TestTrue(TEXT("10th is SR (guaranteed)"), Ten[9].Rarity == ESARarity::SR && Ten[9].bBatchGuarantee);
	TestEqual(TEXT("Exactly one SR"), CountRarity(Ten, ESARarity::SR), 1);

	const TArray<FSARarityRoll> Twenty = Rig.Roller->RollBatch(20, Pity, Rng);
	TestTrue(TEXT("20-pull: 10th guaranteed"), Twenty[9].Rarity == ESARarity::SR);
	TestTrue(TEXT("20-pull: 20th guaranteed"), Twenty[19].Rarity == ESARarity::SR);

	const TArray<FSARarityRoll> Fifteen = Rig.Roller->RollBatch(15, Pity, Rng);
	TestEqual(TEXT("15-pull: only the full batch is guaranteed"), CountRarity(Fifteen, ESARarity::SR), 1);
	TestTrue(TEXT("15-pull: 15th not guaranteed"), Fifteen[14].Rarity == ESARarity::R);

	const TArray<FSARarityRoll> Single = Rig.Roller->RollBatch(1, Pity, Rng);
	TestTrue(TEXT("Single pull has no guarantee"), Single[0].Rarity == ESARarity::R);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAGachaTransactionTest, "SummonArena.Gacha.TransactionIsAtomic", SAGachaTestFlags)
bool FSAGachaTransactionTest::RunTest(const FString& Parameters)
{
	FSAGachaTestRig Rig(FSAGachaTestRig::ZeroRates(50, 10), 1000);
	FRandomStream Rng(4);
	TArray<FSAGachaResult> Results;

	// 1000 젬으로 10연(1200) 불가 -> 아무것도 바뀌면 안 됨
	TestTrue(TEXT("Not enough gems"), Rig.Transaction->Execute(10, Rng, Results) == ESAGachaError::NotEnoughGems);
	TestEqual(TEXT("Gems unchanged"), Rig.Wallet->GetGems(), 1000);
	TestEqual(TEXT("Pity unchanged"), Rig.Pity->GetPullsSinceSSR(), 0);
	TestEqual(TEXT("Roster unchanged"), Rig.Roster->Num(), 0);
	TestEqual(TEXT("No results"), Results.Num(), 0);

	TestTrue(TEXT("Invalid count rejected"), Rig.Transaction->Execute(0, Rng, Results) == ESAGachaError::InvalidCount);

	// 단차 8회 성공
	for (int32 Index = 0; Index < 8; ++Index)
	{
		TestTrue(TEXT("Single pull succeeds"), Rig.Transaction->Execute(1, Rng, Results) == ESAGachaError::None);
		TestEqual(TEXT("One result"), Results.Num(), 1);
	}
	TestEqual(TEXT("Gems spent 8 x 120"), Rig.Wallet->GetGems(), 1000 - 8 * 120);
	TestEqual(TEXT("Pity committed"), Rig.Pity->GetPullsSinceSSR(), 8);
	TestEqual(TEXT("Total pulls committed"), Rig.Pity->GetTotalPulls(), 8);

	// 내장 데이터의 R 등급은 2종 -> 8회 중 중복이 생기며 레벨업
	int32 Copies = 0;
	int32 MaxLevel = 0;
	for (const FSAOwnedMonster& Owned : Rig.Roster->GetAll())
	{
		Copies += Owned.Copies;
		MaxLevel = FMath::Max(MaxLevel, Owned.Level);
	}
	TestEqual(TEXT("Every pull registered"), Copies, 8);
	TestTrue(TEXT("Duplicates leveled up"), MaxLevel >= 2);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS

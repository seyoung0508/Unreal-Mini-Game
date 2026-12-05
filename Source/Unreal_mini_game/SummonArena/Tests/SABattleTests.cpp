// 전투 규칙 자동화 테스트 (월드 없이 실행되는 순수 규칙들)
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "SummonArena/Battle/SABattleRewards.h"
#include "SummonArena/Battle/SABattleRuleEvaluator.h"
#include "SummonArena/Battle/SABattleCostPool.h"
#include "SummonArena/Battle/SAWaveComposer.h"
#include "SummonArena/Battle/SAWaveDirector.h"
#include "SummonArena/Combat/SADamageFormula.h"
#include "SummonArena/Core/SASettings.h"
#include "SummonArena/Core/SATypeRegistry.h"
#include "SummonArena/Data/SAAppearanceCatalog.h"
#include "SummonArena/Data/SADataValidator.h"
#include "SummonArena/Data/SAEnemyCatalog.h"
#include "SummonArena/Data/SAItemCatalog.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Data/SASkillCatalog.h"
#include "SummonArena/Items/SADropTable.h"
#include "SummonArena/Combat/SABasicAttackStrategies.h"
#include "SummonArena/Skills/SASkillEffects.h"
#include "SummonArena/Skills/SATargetingRules.h"
#include "UObject/Package.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
	constexpr EAutomationTestFlags SABattleTestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAElementChartTest, "SummonArena.Combat.ElementChart", SABattleTestFlags)
bool FSAElementChartTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Fire > Nature"), SAElementChart::GetMultiplier(ESAElement::Fire, ESAElement::Nature), 1.5f);
	TestEqual(TEXT("Nature > Water"), SAElementChart::GetMultiplier(ESAElement::Nature, ESAElement::Water), 1.5f);
	TestEqual(TEXT("Water > Fire"), SAElementChart::GetMultiplier(ESAElement::Water, ESAElement::Fire), 1.5f);
	TestEqual(TEXT("Fire vs Water"), SAElementChart::GetMultiplier(ESAElement::Fire, ESAElement::Water), 0.75f);
	TestEqual(TEXT("Light -> Dark"), SAElementChart::GetMultiplier(ESAElement::Light, ESAElement::Dark), 1.5f);
	TestEqual(TEXT("Dark -> Light"), SAElementChart::GetMultiplier(ESAElement::Dark, ESAElement::Light), 1.5f);
	TestEqual(TEXT("Neutral"), SAElementChart::GetMultiplier(ESAElement::Fire, ESAElement::Light), 1.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSADamageFormulaTest, "SummonArena.Combat.DamageFormula", SABattleTestFlags)
bool FSADamageFormulaTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<USAElementalDamageFormula> Formula(NewObject<USAElementalDamageFormula>(GetTransientPackage()));
	Formula->SetSeed(1);
	Formula->SetVarianceEnabled(false);

	FSADamageRequest Request;
	Request.BaseDamage = 100.f;
	Request.Element = ESAElement::Fire;
	Request.CritChance = 0.f;
	FSADefenseInfo Defense;
	Defense.Defense = 100.f;
	Defense.Element = ESAElement::Light;
	TestEqual(TEXT("100 ATK vs 100 DEF = 50"), Formula->Calculate(Request, Defense).Amount, 50.f);

	Defense.Element = ESAElement::Nature;
	TestEqual(TEXT("Advantage x1.5 = 75"), Formula->Calculate(Request, Defense).Amount, 75.f);

	Request.CritChance = 1.f;
	const FSADamageResult Crit = Formula->Calculate(Request, Defense);
	TestTrue(TEXT("Always crit at 100%"), Crit.bCritical);
	TestEqual(TEXT("Crit x1.5 = 112.5 -> 113"), Crit.Amount, 113.f);

	Request.BaseDamage = 0.f;
	Request.CritChance = 0.f;
	TestEqual(TEXT("Minimum damage 1"), Formula->Calculate(Request, Defense).Amount, 1.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAStrategyRegistryTest, "SummonArena.Skills.RegistryDiscoversStrategies", SABattleTestFlags)
bool FSAStrategyRegistryTest::RunTest(const FString& Parameters)
{
	TSATypeRegistry<USASkillEffect> Effects;
	Effects.Build();
	for (const TCHAR* Key : { TEXT("Damage"), TEXT("Heal"), TEXT("StatModifier"), TEXT("Projectile"), TEXT("AddCost"), TEXT("AddGems") })
	{
		TestNotNull(*FString::Printf(TEXT("Effect '%s' registered"), Key), Effects.Find(Key));
	}

	TSATypeRegistry<USATargetingRule> Targeting;
	Targeting.Build();
	for (const TCHAR* Key : { TEXT("NearestEnemyArea"), TEXT("AllAllies"), TEXT("RandomEnemies"), TEXT("Self") })
	{
		TestNotNull(*FString::Printf(TEXT("Targeting '%s' registered"), Key), Targeting.Find(Key));
	}

	TSATypeRegistry<USAAttackBehavior> Attacks;
	Attacks.Build();
	TestNotNull(TEXT("Melee"), Attacks.Find(TEXT("Melee")));
	TestNotNull(TEXT("Ranged"), Attacks.Find(TEXT("Ranged")));

	TSATypeRegistry<USATargetSelector> Selectors;
	Selectors.Build();
	TestNotNull(TEXT("Nearest"), Selectors.Find(TEXT("Nearest")));
	TestNotNull(TEXT("LowestHealth"), Selectors.Find(TEXT("LowestHealth")));
	TestNull(TEXT("Unknown key"), Effects.Find(TEXT("DoesNotExist")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAProjectDataWithTypesTest, "SummonArena.Data.AllTypeKeysResolve", SABattleTestFlags)
bool FSAProjectDataWithTypesTest::RunTest(const FString& Parameters)
{
	const USASettings* Settings = GetDefault<USASettings>();
	UObject* Outer = GetTransientPackage();
	TStrongObjectPtr<USAJsonMonsterCatalog> Monsters(NewObject<USAJsonMonsterCatalog>(Outer));
	TStrongObjectPtr<USAJsonEnemyCatalog> Enemies(NewObject<USAJsonEnemyCatalog>(Outer));
	TStrongObjectPtr<USAJsonSkillCatalog> Skills(NewObject<USAJsonSkillCatalog>(Outer));
	TStrongObjectPtr<USAJsonAppearanceCatalog> Appearances(NewObject<USAJsonAppearanceCatalog>(Outer));
	TStrongObjectPtr<USAJsonItemCatalog> Items(NewObject<USAJsonItemCatalog>(Outer));

	FString Error;
	TestTrue(TEXT("Monsters"), Monsters->LoadFromFile(USASettings::ResolveContentPath(Settings->MonsterDataFile), Error));
	TestTrue(TEXT("Enemies"), Enemies->LoadFromFile(USASettings::ResolveContentPath(Settings->EnemyDataFile), Error));
	TestTrue(TEXT("Skills"), Skills->LoadFromFile(USASettings::ResolveContentPath(Settings->SkillDataFile), Error));
	TestTrue(TEXT("Appearances"), Appearances->LoadFromFile(USASettings::ResolveContentPath(Settings->AppearanceDataFile), Error));
	TestTrue(TEXT("Items"), Items->LoadFromFile(USASettings::ResolveContentPath(Settings->ItemDataFile), Error));
	TestEqual(TEXT("4 drop items"), Items->GetAllItems().Num(), 4);

	TSATypeRegistry<USASkillEffect> Effects;
	TSATypeRegistry<USATargetingRule> Targeting;
	TSATypeRegistry<USAAttackBehavior> Attacks;
	Effects.Build();
	Targeting.Build();
	Attacks.Build();

	FSADataValidationInput Input;
	Input.Monsters = Monsters.Get();
	Input.Enemies = Enemies.Get();
	Input.Skills = Skills.Get();
	Input.Appearances = Appearances.Get();
	Input.Items = Items.Get();
	Input.StarterMonsterIds = Settings->StarterMonsterIds;
	Input.KnownEffectTypes = Effects.GetKeys();
	Input.KnownTargetingTypes = Targeting.GetKeys();
	Input.KnownAttackTypes = Attacks.GetKeys();

	const FSADataValidationReport Report = FSADataValidator::Validate(Input);
	for (const FString& Err : Report.Errors)
	{
		AddError(Err);
	}
	TestTrue(TEXT("Every JSON type key maps to a C++ strategy"), Report.IsValid());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSACostPoolTest, "SummonArena.Battle.SkillCostPool", SABattleTestFlags)
bool FSACostPoolTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<USABattleCostPool> Pool(NewObject<USABattleCostPool>(GetTransientPackage()));
	Pool->Configure(10.f, 1.f, 3.f);
	TestFalse(TEXT("Cannot spend 4 with 3"), Pool->TrySpendCost(4.f));
	Pool->Tick(1.f);
	TestTrue(TEXT("Can spend 4 after regen"), Pool->TrySpendCost(4.f));
	TestEqual(TEXT("0 left"), Pool->GetCurrentCost(), 0.f);
	Pool->AddCost(100.f);
	TestEqual(TEXT("Capped at max"), Pool->GetCurrentCost(), 10.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSARuleEvaluatorTest, "SummonArena.Battle.RuleEvaluator", SABattleTestFlags)
bool FSARuleEvaluatorTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<USABattleRuleEvaluator> Rules(NewObject<USABattleRuleEvaluator>(GetTransientPackage()));
	FSABattleSnapshot Snapshot;
	Snapshot.AlliesAlive = 3;
	Snapshot.TotalWaves = 3;
	Snapshot.WavesSpawned = 1;
	Snapshot.EnemiesAlive = 2;
	TestTrue(TEXT("Ongoing"), Rules->Evaluate(Snapshot) == ESABattleOutcome::Ongoing);

	Snapshot.EnemiesAlive = 0;
	TestTrue(TEXT("Wave cleared but more waves -> ongoing"), Rules->Evaluate(Snapshot) == ESABattleOutcome::Ongoing);

	Snapshot.WavesSpawned = 3;
	TestTrue(TEXT("All waves cleared -> victory"), Rules->Evaluate(Snapshot) == ESABattleOutcome::Victory);

	Snapshot.bCommanderAlive = false;
	TestTrue(TEXT("Commander down -> defeat"), Rules->Evaluate(Snapshot) == ESABattleOutcome::Defeat);

	Snapshot.bCommanderAlive = true;
	Snapshot.AlliesAlive = 0;
	TestTrue(TEXT("Team wiped -> defeat"), Rules->Evaluate(Snapshot) == ESABattleOutcome::Defeat);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAWaveTest, "SummonArena.Battle.WavesAndBoss", SABattleTestFlags)
bool FSAWaveTest::RunTest(const FString& Parameters)
{
	UObject* Outer = GetTransientPackage();
	TStrongObjectPtr<USAJsonEnemyCatalog> Enemies(NewObject<USAJsonEnemyCatalog>(Outer));
	FString Error;
	TestTrue(TEXT("Enemies load"), Enemies->LoadFromFile(USASettings::ResolveContentPath(GetDefault<USASettings>()->EnemyDataFile), Error));

	TStrongObjectPtr<USAScalingWaveComposer> Composer(NewObject<USAScalingWaveComposer>(Outer));
	FRandomStream Rng(9);
	TArray<FSAEnemySpawn> Spawns;

	TestEqual(TEXT("Stage 1 has 3 waves"), Composer->GetWaveCount(1), 3);
	TestEqual(TEXT("Stage 5 has 4 waves"), Composer->GetWaveCount(5), 4);

	Composer->BuildWave(1, 0, *Enemies, Rng, Spawns);
	TestEqual(TEXT("Stage1 wave1: 2 enemies"), Spawns.Num(), 2);
	TestFalse(TEXT("No boss in first wave"), Spawns.ContainsByPredicate([](const FSAEnemySpawn& S) { return S.bIsBoss; }));

	Composer->BuildWave(1, 2, *Enemies, Rng, Spawns);
	const FSAEnemySpawn* Boss = Spawns.FindByPredicate([](const FSAEnemySpawn& S) { return S.bIsBoss; });
	TestNotNull(TEXT("Boss in final wave"), Boss);
	if (Boss)
	{
		TestTrue(TEXT("Boss is buffed"), Boss->Definition.Stats.MaxHealth >= 1400.f * 4.f - 1.f);
	}

	TStrongObjectPtr<USAWaveDirector> Director(NewObject<USAWaveDirector>(Outer));
	Director->Start(2, 1.f);
	TestFalse(TEXT("Not yet"), Director->Tick(0.5f));
	TestTrue(TEXT("First wave due"), Director->Tick(0.6f));
	Director->MarkSpawned();
	Director->NotifyWaveCleared(2.f);
	TestTrue(TEXT("Next wave pending"), Director->IsWavePending());
	TestTrue(TEXT("Second wave due"), Director->Tick(2.1f));
	Director->MarkSpawned();
	TestFalse(TEXT("No more waves"), Director->HasMoreWaves());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSADropAndRewardTest, "SummonArena.Battle.DropsAndRewards", SABattleTestFlags)
bool FSADropAndRewardTest::RunTest(const FString& Parameters)
{
	UObject* Outer = GetTransientPackage();
	TStrongObjectPtr<USAJsonItemCatalog> Items(NewObject<USAJsonItemCatalog>(Outer));
	FString Error;
	TestTrue(TEXT("Items load"), Items->LoadFromFile(USASettings::ResolveContentPath(GetDefault<USASettings>()->ItemDataFile), Error));

	TStrongObjectPtr<USADropTable> Drops(NewObject<USADropTable>(Outer));
	Drops->Initialize(Items.Get(), 1.f);
	FRandomStream Rng(5);
	TSet<FName> Seen;
	for (int32 Index = 0; Index < 400; ++Index)
	{
		if (const FSAItemDefinition* Item = Drops->Roll(Rng))
		{
			Seen.Add(Item->Id);
		}
	}
	TestEqual(TEXT("All 4 items can drop"), Seen.Num(), 4);

	Drops->Initialize(Items.Get(), 0.f);
	TestNull(TEXT("0% chance drops nothing"), Drops->Roll(Rng));

	TStrongObjectPtr<USABattleRewards> Rewards(NewObject<USABattleRewards>(Outer));
	Rewards->Configure(300, 100, 50);
	Rewards->AddBonusGems(40);
	TestEqual(TEXT("Victory stage 2: 300 + 200 + 40"), Rewards->CalculateReward(true, 2), 540);
	TestEqual(TEXT("Defeat: 50 + 40"), Rewards->CalculateReward(false, 2), 90);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS

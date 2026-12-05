#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "SummonArena/Core/SASettings.h"
#include "SummonArena/Data/SABuiltInData.h"
#include "SummonArena/Data/SADataValidator.h"
#include "SummonArena/Data/SAEnemyCatalog.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Data/SASkillCatalog.h"
#include "UObject/Package.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
	constexpr EAutomationTestFlags SADataTestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter;

	FSADataValidationReport ValidateCatalogs(const USAMonsterCatalog* Monsters, const USAEnemyCatalog* Enemies, const USASkillCatalog* Skills)
	{
		FSADataValidationInput Input;
		Input.Monsters = Monsters;
		Input.Enemies = Enemies;
		Input.Skills = Skills;
		Input.StarterMonsterIds = GetDefault<USASettings>()->StarterMonsterIds;
		return FSADataValidator::Validate(Input);
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAProjectDataTest, "SummonArena.Data.ProjectJsonIsValid", SADataTestFlags)
bool FSAProjectDataTest::RunTest(const FString& Parameters)
{
	const USASettings* Settings = GetDefault<USASettings>();
	UObject* Outer = GetTransientPackage();
	TStrongObjectPtr<USAJsonMonsterCatalog> Monsters(NewObject<USAJsonMonsterCatalog>(Outer));
	TStrongObjectPtr<USAJsonEnemyCatalog> Enemies(NewObject<USAJsonEnemyCatalog>(Outer));
	TStrongObjectPtr<USAJsonSkillCatalog> Skills(NewObject<USAJsonSkillCatalog>(Outer));

	FString Error;
	TestTrue(TEXT("Monsters.json loads"), Monsters->LoadFromFile(USASettings::ResolveContentPath(Settings->MonsterDataFile), Error));
	TestTrue(TEXT("Enemies.json loads"), Enemies->LoadFromFile(USASettings::ResolveContentPath(Settings->EnemyDataFile), Error));
	TestTrue(TEXT("Skills.json loads"), Skills->LoadFromFile(USASettings::ResolveContentPath(Settings->SkillDataFile), Error));

	TestEqual(TEXT("12 monsters"), Monsters->GetAllMonsters().Num(), 12);
	TestEqual(TEXT("5 enemies"), Enemies->GetAllEnemies().Num(), 5);

	TArray<const FSAMonsterDefinition*> Pool;
	Monsters->GetMonstersByRarity(ESARarity::SSR, Pool);
	TestEqual(TEXT("3 SSR"), Pool.Num(), 3);
	Monsters->GetMonstersByRarity(ESARarity::SR, Pool);
	TestEqual(TEXT("4 SR"), Pool.Num(), 4);
	Monsters->GetMonstersByRarity(ESARarity::R, Pool);
	TestEqual(TEXT("5 R"), Pool.Num(), 5);

	// 필드 매핑 확인 (enum 문자열, 중첩 구조체, TMap 파라미터)
	const FSAMonsterDefinition* Drake = Monsters->FindMonster(TEXT("aurora_drake"));
	TestNotNull(TEXT("aurora_drake exists"), Drake);
	if (Drake)
	{
		TestTrue(TEXT("Rarity parsed"), Drake->Rarity == ESARarity::SSR);
		TestTrue(TEXT("Element parsed"), Drake->Element == ESAElement::Light);
		TestEqual(TEXT("Nested stats parsed"), Drake->Stats.Attack, 190.f);
		TestTrue(TEXT("BasicAttack parsed"), Drake->BasicAttack.Type == FName(TEXT("Ranged")));
	}
	const FSASkillDefinition* Riptide = Skills->FindSkill(TEXT("skill_riptide"));
	TestNotNull(TEXT("skill_riptide exists"), Riptide);
	if (Riptide)
	{
		TestEqual(TEXT("Two effects"), Riptide->Effects.Num(), 2);
		TestEqual(TEXT("Targeting param parsed"), Riptide->Targeting.GetParam(TEXT("Radius"), 0.f), 380.f);
	}

	const FSADataValidationReport Report = ValidateCatalogs(Monsters.Get(), Enemies.Get(), Skills.Get());
	for (const FString& Err : Report.Errors)
	{
		AddError(Err);
	}
	TestTrue(TEXT("Project data passes validation"), Report.IsValid());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAFallbackDataTest, "SummonArena.Data.FallbackIsValid", SADataTestFlags)
bool FSAFallbackDataTest::RunTest(const FString& Parameters)
{
	UObject* Outer = GetTransientPackage();
	TStrongObjectPtr<USAJsonMonsterCatalog> Monsters(NewObject<USAJsonMonsterCatalog>(Outer));
	TStrongObjectPtr<USAJsonEnemyCatalog> Enemies(NewObject<USAJsonEnemyCatalog>(Outer));
	TStrongObjectPtr<USAJsonSkillCatalog> Skills(NewObject<USAJsonSkillCatalog>(Outer));

	FString Error;
	TestTrue(TEXT("Fallback monsters parse"), Monsters->LoadFromString(SABuiltInData::MonstersJson(), Error));
	TestTrue(TEXT("Fallback enemies parse"), Enemies->LoadFromString(SABuiltInData::EnemiesJson(), Error));
	TestTrue(TEXT("Fallback skills parse"), Skills->LoadFromString(SABuiltInData::SkillsJson(), Error));

	const FSADataValidationReport Report = ValidateCatalogs(Monsters.Get(), Enemies.Get(), Skills.Get());
	for (const FString& Err : Report.Errors)
	{
		AddError(Err);
	}
	TestTrue(TEXT("Fallback data passes validation"), Report.IsValid());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAValidatorCatchesErrorsTest, "SummonArena.Data.ValidatorCatchesErrors", SADataTestFlags)
bool FSAValidatorCatchesErrorsTest::RunTest(const FString& Parameters)
{
	UObject* Outer = GetTransientPackage();
	TStrongObjectPtr<USAJsonMonsterCatalog> Monsters(NewObject<USAJsonMonsterCatalog>(Outer));
	TStrongObjectPtr<USAJsonEnemyCatalog> Enemies(NewObject<USAJsonEnemyCatalog>(Outer));
	TStrongObjectPtr<USAJsonSkillCatalog> Skills(NewObject<USAJsonSkillCatalog>(Outer));

	// 잘못된 스킬 참조 + 중복 ID + SSR/SR 풀 없음
	const FString BadMonsters = TEXT(R"({ "Monsters": [
		{ "Id": "dup", "Name": "A", "Rarity": "R", "SkillId": "missing_skill" },
		{ "Id": "dup", "Name": "B", "Rarity": "R", "SkillId": "missing_skill" } ] })");
	FString Error;
	Monsters->LoadFromString(BadMonsters, Error);
	Enemies->LoadFromString(SABuiltInData::EnemiesJson(), Error);
	Skills->LoadFromString(SABuiltInData::SkillsJson(), Error);

	FSADataValidationInput Input;
	Input.Monsters = Monsters.Get();
	Input.Enemies = Enemies.Get();
	Input.Skills = Skills.Get();
	Input.StarterMonsterIds = { TEXT("nobody") };
	const FSADataValidationReport Report = FSADataValidator::Validate(Input);

	auto HasError = [&Report](const TCHAR* Fragment)
	{
		return Report.Errors.ContainsByPredicate([Fragment](const FString& E) { return E.Contains(Fragment); });
	};
	TestFalse(TEXT("Report is invalid"), Report.IsValid());
	TestTrue(TEXT("Detects duplicate id"), HasError(TEXT("duplicate Id")));
	TestTrue(TEXT("Detects missing skill"), HasError(TEXT("missing_skill")));
	TestTrue(TEXT("Detects empty gacha pool"), HasError(TEXT("pool")));
	TestTrue(TEXT("Detects missing starter"), HasError(TEXT("nobody")));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS

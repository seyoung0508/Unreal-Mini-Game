#include "SummonArena/Data/SADataSubsystem.h"
#include "SummonArena/Data/SABuiltInData.h"
#include "SummonArena/Data/SAEnemyCatalog.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Data/SASkillCatalog.h"
#include "SummonArena/Core/SALog.h"
#include "SummonArena/Core/SASettings.h"

void USADataSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadCatalogs();
	RunValidation();
}

void USADataSubsystem::LoadCatalogs()
{
	const USASettings* Settings = GetDefault<USASettings>();
	bUsingFallback = false;

	// 세 파일은 서로 ID 로 참조하므로, 하나라도 실패하면 세트 전체를 내장 데이터로 교체한다 (참조 불일치 방지)
	USAJsonMonsterCatalog* Monsters = NewObject<USAJsonMonsterCatalog>(this);
	USAJsonEnemyCatalog* Enemies = NewObject<USAJsonEnemyCatalog>(this);
	USAJsonSkillCatalog* Skills = NewObject<USAJsonSkillCatalog>(this);

	FString Error;
	const bool bLoaded =
		Monsters->LoadFromFile(USASettings::ResolveContentPath(Settings->MonsterDataFile), Error) &&
		Enemies->LoadFromFile(USASettings::ResolveContentPath(Settings->EnemyDataFile), Error) &&
		Skills->LoadFromFile(USASettings::ResolveContentPath(Settings->SkillDataFile), Error);

	if (!bLoaded)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("Data load failed (%s). Using built-in fallback data."), *Error);
		bUsingFallback = true;
		Monsters = NewObject<USAJsonMonsterCatalog>(this);
		Enemies = NewObject<USAJsonEnemyCatalog>(this);
		Skills = NewObject<USAJsonSkillCatalog>(this);
		Monsters->LoadFromString(SABuiltInData::MonstersJson(), Error);
		Enemies->LoadFromString(SABuiltInData::EnemiesJson(), Error);
		Skills->LoadFromString(SABuiltInData::SkillsJson(), Error);
	}

	MonsterCatalog = Monsters;
	EnemyCatalog = Enemies;
	SkillCatalog = Skills;

	UE_LOG(LogSummonArena, Log, TEXT("Data loaded: %d monsters, %d enemies, %d skills%s"),
		MonsterCatalog->GetAllMonsters().Num(), EnemyCatalog->GetAllEnemies().Num(), SkillCatalog->GetAllSkills().Num(),
		bUsingFallback ? TEXT(" (fallback)") : TEXT(""));
}

void USADataSubsystem::RunValidation()
{
	FSADataValidationInput Input;
	Input.Monsters = MonsterCatalog;
	Input.Enemies = EnemyCatalog;
	Input.Skills = SkillCatalog;
	Input.StarterMonsterIds = GetDefault<USASettings>()->StarterMonsterIds;

	ValidationReport = FSADataValidator::Validate(Input);
	for (const FString& Warning : ValidationReport.Warnings)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("[Data] %s"), *Warning);
	}
	for (const FString& Err : ValidationReport.Errors)
	{
		UE_LOG(LogSummonArena, Error, TEXT("[Data] %s"), *Err);
	}
	UE_LOG(LogSummonArena, Log, TEXT("Data validation: %d errors, %d warnings"), ValidationReport.Errors.Num(), ValidationReport.Warnings.Num());
}

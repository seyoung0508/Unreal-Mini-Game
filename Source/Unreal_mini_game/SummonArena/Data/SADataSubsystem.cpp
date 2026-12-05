#include "SummonArena/Data/SADataSubsystem.h"
#include "SummonArena/Data/SAAppearanceCatalog.h"
#include "SummonArena/Data/SABuiltInData.h"
#include "SummonArena/Data/SAEnemyCatalog.h"
#include "SummonArena/Data/SAItemCatalog.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Data/SASkillCatalog.h"
#include "SummonArena/Data/SAJsonLoader.h"
#include "SummonArena/Core/SALog.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/Core/SASettings.h"

void USADataSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadStrings();
	LoadCatalogs();
	Validate({}, {}, {}); // 타입 검사 없는 1차 검증 (참조/범위)
}

void USADataSubsystem::LoadCatalogs()
{
	const USASettings* Settings = GetDefault<USASettings>();
	bUsingFallback = false;

	// 파일들은 서로 ID 로 참조하므로, 하나라도 실패하면 세트 전체를 내장 데이터로 교체한다 (참조 불일치 방지)
	USAJsonMonsterCatalog* Monsters = NewObject<USAJsonMonsterCatalog>(this);
	USAJsonEnemyCatalog* Enemies = NewObject<USAJsonEnemyCatalog>(this);
	USAJsonSkillCatalog* Skills = NewObject<USAJsonSkillCatalog>(this);
	USAJsonAppearanceCatalog* Appearances = NewObject<USAJsonAppearanceCatalog>(this);
	USAJsonItemCatalog* Items = NewObject<USAJsonItemCatalog>(this);

	FString Error;
	const bool bLoaded =
		Monsters->LoadFromFile(USASettings::ResolveContentPath(Settings->MonsterDataFile), Error) &&
		Enemies->LoadFromFile(USASettings::ResolveContentPath(Settings->EnemyDataFile), Error) &&
		Skills->LoadFromFile(USASettings::ResolveContentPath(Settings->SkillDataFile), Error) &&
		Appearances->LoadFromFile(USASettings::ResolveContentPath(Settings->AppearanceDataFile), Error) &&
		Items->LoadFromFile(USASettings::ResolveContentPath(Settings->ItemDataFile), Error);

	if (!bLoaded)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("Data load failed (%s). Using built-in fallback data."), *Error);
		bUsingFallback = true;
		Monsters = NewObject<USAJsonMonsterCatalog>(this);
		Enemies = NewObject<USAJsonEnemyCatalog>(this);
		Skills = NewObject<USAJsonSkillCatalog>(this);
		Appearances = NewObject<USAJsonAppearanceCatalog>(this);
		Items = NewObject<USAJsonItemCatalog>(this);
		Monsters->LoadFromString(SABuiltInData::MonstersJson(), Error);
		Enemies->LoadFromString(SABuiltInData::EnemiesJson(), Error);
		Skills->LoadFromString(SABuiltInData::SkillsJson(), Error);
		Appearances->LoadFromString(SABuiltInData::AppearancesJson(), Error);
		Items->LoadFromString(SABuiltInData::ItemsJson(), Error);
	}

	MonsterCatalog = Monsters;
	EnemyCatalog = Enemies;
	SkillCatalog = Skills;
	AppearanceCatalog = Appearances;
	ItemCatalog = Items;

	UE_LOG(LogSummonArena, Log, TEXT("Data loaded: %d monsters, %d enemies, %d skills, %d appearances, %d items%s"),
		MonsterCatalog->GetAllMonsters().Num(), EnemyCatalog->GetAllEnemies().Num(), SkillCatalog->GetAllSkills().Num(),
		AppearanceCatalog->GetAllAppearances().Num(), ItemCatalog->GetAllItems().Num(), bUsingFallback ? TEXT(" (fallback)") : TEXT(""));
}

const FSADataValidationReport& USADataSubsystem::Validate(const TSet<FName>& KnownTargetingTypes, const TSet<FName>& KnownEffectTypes, const TSet<FName>& KnownAttackTypes)
{
	FSADataValidationInput Input;
	Input.Monsters = MonsterCatalog;
	Input.Enemies = EnemyCatalog;
	Input.Skills = SkillCatalog;
	Input.Appearances = AppearanceCatalog;
	Input.Items = ItemCatalog;
	Input.StarterMonsterIds = GetDefault<USASettings>()->StarterMonsterIds;
	Input.KnownTargetingTypes = KnownTargetingTypes;
	Input.KnownEffectTypes = KnownEffectTypes;
	Input.KnownAttackTypes = KnownAttackTypes;

	ValidationReport = FSADataValidator::Validate(Input);
	for (const FString& Warning : ValidationReport.Warnings)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("[Data] %s"), *Warning);
	}
	for (const FString& Err : ValidationReport.Errors)
	{
		UE_LOG(LogSummonArena, Error, TEXT("[Data] %s"), *Err);
	}
	UE_LOG(LogSummonArena, Log, TEXT("Data validation (types checked: %s): %d errors, %d warnings"),
		KnownEffectTypes.Num() > 0 ? TEXT("yes") : TEXT("no"), ValidationReport.Errors.Num(), ValidationReport.Warnings.Num());
	return ValidationReport;
}

void USADataSubsystem::LoadStrings()
{
	FSAStringTableFile Table;
	FString Error;
	const FString Path = USASettings::ResolveContentPath(GetDefault<USASettings>()->StringDataFile);
	if (FSAJsonLoader::LoadStruct(Path, Table, Error))
	{
		SAText::SetTable(Table.Strings);
		UE_LOG(LogSummonArena, Log, TEXT("String table loaded: %d entries"), Table.Strings.Num());
	}
	else
	{
		UE_LOG(LogSummonArena, Warning, TEXT("String table not loaded (%s). Using English defaults."), *Error);
	}
}

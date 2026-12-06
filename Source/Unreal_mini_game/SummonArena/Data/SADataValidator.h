#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypes.h"

class USAMonsterCatalog;
class USAEnemyCatalog;
class USASkillCatalog;
class USAAppearanceCatalog;
class USAItemCatalog;

struct UNREAL_MINI_GAME_API FSADataValidationReport
{
	TArray<FString> Errors;
	TArray<FString> Warnings;

	bool IsValid() const { return Errors.Num() == 0; }
};

struct UNREAL_MINI_GAME_API FSADataValidationInput
{
	const USAMonsterCatalog* Monsters = nullptr;
	const USAEnemyCatalog* Enemies = nullptr;
	const USASkillCatalog* Skills = nullptr;
	const USAAppearanceCatalog* Appearances = nullptr;
	const USAItemCatalog* Items = nullptr;
	TArray<FName> StarterMonsterIds;

	TSet<FName> KnownTargetingTypes;
	TSet<FName> KnownEffectTypes;
	TSet<FName> KnownAttackTypes;
};

class UNREAL_MINI_GAME_API FSADataValidator
{
public:
	static FSADataValidationReport Validate(const FSADataValidationInput& Input);

private:
	static void ValidateUnits(const TArray<FSAMonsterDefinition>& Units, const TCHAR* Label, const FSADataValidationInput& Input,
		bool bSkillRequired, FSADataValidationReport& Report);
	static void ValidateSkills(const FSADataValidationInput& Input, FSADataValidationReport& Report);
	static void ValidateItems(const FSADataValidationInput& Input, FSADataValidationReport& Report);
	static void ValidateEffectList(const FString& Where, const FSASkillTargeting& Targeting, const TArray<FSASkillEffectSpec>& Effects,
		const FSADataValidationInput& Input, FSADataValidationReport& Report);
};

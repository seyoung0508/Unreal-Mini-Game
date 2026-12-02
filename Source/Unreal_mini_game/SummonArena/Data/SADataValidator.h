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

/** 검증에 필요한 입력 (카탈로그는 읽기 전용 추상만 받는다) */
struct UNREAL_MINI_GAME_API FSADataValidationInput
{
	const USAMonsterCatalog* Monsters = nullptr;
	const USAEnemyCatalog* Enemies = nullptr;
	const USASkillCatalog* Skills = nullptr;
	/** 선택: 지정하면 AppearanceId 참조와 아이템 정의도 검사 */
	const USAAppearanceCatalog* Appearances = nullptr;
	const USAItemCatalog* Items = nullptr;
	TArray<FName> StarterMonsterIds;

	/** 비어 있으면 타입 검사를 건너뜀 (2차 개발에서 전략 레지스트리가 채워 넣음) */
	TSet<FName> KnownTargetingTypes;
	TSet<FName> KnownEffectTypes;
	TSet<FName> KnownAttackTypes;
};

/**
 * 데이터 무결성 검사만 담당 (SRP). 상태가 없는 순수 함수.
 *  - ID 중복/누락, 이름 누락, 능력치 범위
 *  - 몬스터/적 -> 스킬 ID 참조 존재
 *  - 가챠 등급별 풀이 비어 있지 않은지
 *  - 스타터 몬스터 존재
 *  - (옵션) 타입 키가 등록된 전략 클래스에 존재하는지
 */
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

#pragma once

#include "CoreMinimal.h"
#include "SATypes.generated.h"

/*
 * SummonArena 공용 데이터 타입.
 * 로직이 없는 순수 데이터(SRP)이며, JSON / SaveGame / 게임 로직이 모두 이 정의를 공유한다.
 * JSON 키 이름 = UPROPERTY 이름 (FJsonObjectConverter 가 자동 매핑).
 */

/** 등급. 정수값 순서 = 높은 등급일수록 큼 (비교 연산에 사용) */
UENUM(BlueprintType)
enum class ESARarity : uint8
{
	R = 0,
	SR = 1,
	SSR = 2
};

/** 속성 (상성: Fire > Nature > Water > Fire, Light <-> Dark) */
UENUM(BlueprintType)
enum class ESAElement : uint8
{
	Fire,
	Water,
	Nature,
	Light,
	Dark
};

/** 역할 */
UENUM(BlueprintType)
enum class ESARole : uint8
{
	Striker,
	Tank,
	Shooter,
	Healer
};

/** 전투 능력치 */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAStatBlock
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float MaxHealth = 1000.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float Attack = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float Defense = 30.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float MoveSpeed = 350.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float AttackRange = 180.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float AttackInterval = 1.2f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float CritChance = 0.1f;

	/** 레벨 보정: HP/ATK/DEF 에 (1 + Growth * (Level-1)) 배율 */
	FSAStatBlock ScaledForLevel(int32 Level, float GrowthPerLevel) const;
};

/** 기본 공격 방식 (타입 키는 2차 개발의 전략 클래스 레지스트리에서 해석) */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSABasicAttackDefinition
{
	GENERATED_BODY()

	/** "Melee" / "Ranged" */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack") FName Type = TEXT("Melee");
	/** "Nearest" / "LowestHealth" */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack") FName Targeting = TEXT("Nearest");
};

/** 몬스터(아군) / 적 공용 정의 */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAMonsterDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FName Id;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") ESARarity Rarity = ESARarity::R;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") ESAElement Element = ESAElement::Fire;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") ESARole Role = ESARole::Striker;
	/** 외형 프리셋 ID (2차 개발: Appearances.json) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FName AppearanceId;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") float BodyScale = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FSAStatBlock Stats;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FSABasicAttackDefinition BasicAttack;
	/** Skills.json 의 스킬 ID (ID 참조만 하므로 스킬을 몬스터와 독립적으로 추가/재사용 가능) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FName SkillId;
};

/** 파라미터 묶음 (효과/타겟팅 종류마다 필요한 값만 꺼내 씀 -> 구조체 변경 없이 확장) */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSASkillTargeting
{
	GENERATED_BODY()

	/** "NearestEnemyArea" / "AllAllies" / "RandomEnemies" / "Self" */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FName Type;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") TMap<FName, float> Params;

	float GetParam(FName Key, float DefaultValue) const;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSASkillEffectSpec
{
	GENERATED_BODY()

	/** "Damage" / "Heal" / "StatModifier" / "Projectile" ... */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FName Type;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") TMap<FName, float> Params;

	float GetParam(FName Key, float DefaultValue) const;
};

/** 스킬 = 타겟팅 1개 + 효과 N개 */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSASkillDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FName Id;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") float Cost = 3.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FSASkillTargeting Targeting;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") TArray<FSASkillEffectSpec> Effects;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FName FxPreset;
};

/** ---- JSON 파일 최상위 구조 ---- */
USTRUCT()
struct UNREAL_MINI_GAME_API FSAMonsterDataFile
{
	GENERATED_BODY()
	UPROPERTY() TArray<FSAMonsterDefinition> Monsters;
};

USTRUCT()
struct UNREAL_MINI_GAME_API FSAEnemyDataFile
{
	GENERATED_BODY()
	UPROPERTY() TArray<FSAMonsterDefinition> Enemies;
};

USTRUCT()
struct UNREAL_MINI_GAME_API FSASkillDataFile
{
	GENERATED_BODY()
	UPROPERTY() TArray<FSASkillDefinition> Skills;
};

/** ---- 플레이어 진행 데이터 ---- */

/** 보유 몬스터 (중복 획득 = Level+1) */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAOwnedMonster
{
	GENERATED_BODY()

	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Roster") FName Id;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Roster") int32 Level = 1;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Roster") int32 Copies = 1;
};

/** 천장 스택 */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAPityState
{
	GENERATED_BODY()

	/** 마지막 SSR 이후 뽑은 횟수 */
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Gacha") int32 PullsSinceSSR = 0;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Gacha") int32 TotalPulls = 0;
};

/** 세이브 파일에 기록되는 전체 프로필 (저장 매체와 무관한 순수 데이터) */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAProfileData
{
	GENERATED_BODY()

	static constexpr int32 CurrentSchemaVersion = 1;

	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") int32 SchemaVersion = CurrentSchemaVersion;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") int32 Gems = 0;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") int32 Stage = 1;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") TArray<FSAOwnedMonster> Roster;
	/** 편성 순서 = 스킬 키 1/2/3 */
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") TArray<FName> Formation;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") FSAPityState Pity;
};

/** ---- 가챠 ---- */

/** 가챠 수치 설정 (Project Settings / DefaultGame.ini 에서 수정) */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAGachaRateConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0", ClampMax = "1")) float SSRRate = 0.03f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0", ClampMax = "1")) float SRRate = 0.185f;
	/** SSR 없이 이 횟수째 뽑기는 SSR 확정 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "1")) int32 HardPity = 50;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0")) int32 CostPerPull = 120;
	/** N 연차마다 GuaranteedMinRarity 이상 1개 보장 (0 = 보장 없음) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0")) int32 GuaranteeBatchSize = 10;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha") ESARarity GuaranteedMinRarity = ESARarity::SR;
};

/** 가챠 1회 결과 */
USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAGachaResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Gacha") FName Id;
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") ESARarity Rarity = ESARarity::R;
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") bool bIsNew = false;
	/** 천장 또는 10연 보장으로 나온 결과 */
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") bool bGuaranteed = false;
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") int32 LevelAfter = 1;
};

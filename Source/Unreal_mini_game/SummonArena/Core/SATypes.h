#pragma once

#include "CoreMinimal.h"
#include "SATypes.generated.h"

UENUM(BlueprintType)
enum class ESARarity : uint8
{
	R = 0,
	SR = 1,
	SSR = 2
};

UENUM(BlueprintType)
enum class ESAElement : uint8
{
	Fire,
	Water,
	Nature,
	Light,
	Dark
};

UENUM(BlueprintType)
enum class ESARole : uint8
{
	Striker,
	Tank,
	Shooter,
	Healer
};

UENUM(BlueprintType)
enum class ESATeam : uint8
{
	Ally,
	Enemy
};

UENUM(BlueprintType)
enum class ESAShape : uint8
{
	Sphere,
	Cube,
	Cylinder,
	Cone,
	Plane
};

UENUM(BlueprintType)
enum class ESAColorSource : uint8
{
	Element,
	ElementLight,
	ElementDark,
	Rarity,
	Eye,
	Fixed
};

UENUM(BlueprintType)
enum class ESAFxPreset : uint8
{
	None,
	Burst,
	HitSpark,
	Shockwave,
	SummonPillar,
	Heal,
	Buff,
	Death
};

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

	FSAStatBlock ScaledForLevel(int32 Level, float GrowthPerLevel) const;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSABasicAttackDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack") FName Type = TEXT("Melee");
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack") FName Targeting = TEXT("Nearest");
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAMonsterDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FName Id;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") ESARarity Rarity = ESARarity::R;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") ESAElement Element = ESAElement::Fire;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") ESARole Role = ESARole::Striker;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FName AppearanceId;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") float BodyScale = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FSAStatBlock Stats;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FSABasicAttackDefinition BasicAttack;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster") FName SkillId;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSASkillTargeting
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FName Type;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") TMap<FName, float> Params;

	float GetParam(FName Key, float DefaultValue) const;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSASkillEffectSpec
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") FName Type;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill") TMap<FName, float> Params;

	float GetParam(FName Key, float DefaultValue) const;
};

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

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAStatModifier
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float AttackMultiplier = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float DefenseMultiplier = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats") float Duration = 5.f;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAAppearancePart
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") ESAShape Shape = ESAShape::Sphere;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") FString MeshAsset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") bool bKeepAssetMaterials = true;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") FVector Offset = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") FVector Scale = FVector::OneVector;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") FRotator Rotation = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") ESAColorSource Color = ESAColorSource::Element;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") FLinearColor FixedColor = FLinearColor::White;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") ESARarity MinRarity = ESARarity::R;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") bool bBossOnly = false;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAAppearanceDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") FName Id;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") float CapsuleRadius = 45.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") float CapsuleHalfHeight = 80.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Appearance") TArray<FSAAppearancePart> Parts;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAItemDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item") FName Id;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item") FString Label;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item") FLinearColor Color = FLinearColor::White;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item") float DropWeight = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item") FSASkillTargeting Targeting;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item") TArray<FSASkillEffectSpec> Effects;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item") FName FxPreset;
};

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

USTRUCT()
struct UNREAL_MINI_GAME_API FSAAppearanceDataFile
{
	GENERATED_BODY()
	UPROPERTY() TArray<FSAAppearanceDefinition> Appearances;
};

USTRUCT()
struct UNREAL_MINI_GAME_API FSAItemDataFile
{
	GENERATED_BODY()
	UPROPERTY() TArray<FSAItemDefinition> Items;
};

USTRUCT()
struct UNREAL_MINI_GAME_API FSAStringTableFile
{
	GENERATED_BODY()
	UPROPERTY() TMap<FString, FString> Strings;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAOwnedMonster
{
	GENERATED_BODY()

	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Roster") FName Id;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Roster") int32 Level = 1;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Roster") int32 Copies = 1;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAPityState
{
	GENERATED_BODY()

	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Gacha") int32 PullsSinceSSR = 0;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Gacha") int32 TotalPulls = 0;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAProfileData
{
	GENERATED_BODY()

	static constexpr int32 CurrentSchemaVersion = 1;

	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") int32 SchemaVersion = CurrentSchemaVersion;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") int32 Gems = 0;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") int32 Stage = 1;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") TArray<FSAOwnedMonster> Roster;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") TArray<FName> Formation;
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Profile") FSAPityState Pity;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAGachaRateConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0", ClampMax = "1")) float SSRRate = 0.03f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0", ClampMax = "1")) float SRRate = 0.185f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "1")) int32 HardPity = 50;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0")) int32 CostPerPull = 120;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha", meta = (ClampMin = "0")) int32 GuaranteeBatchSize = 10;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gacha") ESARarity GuaranteedMinRarity = ESARarity::SR;
};

USTRUCT(BlueprintType)
struct UNREAL_MINI_GAME_API FSAGachaResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Gacha") FName Id;
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") ESARarity Rarity = ESARarity::R;
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") bool bIsNew = false;
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") bool bGuaranteed = false;
	UPROPERTY(BlueprintReadOnly, Category = "Gacha") int32 LevelAfter = 1;
};

namespace SAStyle
{
	UNREAL_MINI_GAME_API FLinearColor ElementColor(ESAElement Element);
	UNREAL_MINI_GAME_API FLinearColor RarityColor(ESARarity Rarity);
	UNREAL_MINI_GAME_API FString RarityLabel(ESARarity Rarity);
	UNREAL_MINI_GAME_API FString ElementLabel(ESAElement Element);
}

namespace SATeamUtil
{
	inline ESATeam Opposite(ESATeam Team) { return Team == ESATeam::Ally ? ESATeam::Enemy : ESATeam::Ally; }
}

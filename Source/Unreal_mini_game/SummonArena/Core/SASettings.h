#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UObject/SoftObjectPath.h"
#include "SummonArena/Core/SATypes.h"
#include "SASettings.generated.h"

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Summon Arena"))
class UNREAL_MINI_GAME_API USASettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	USASettings();

	UPROPERTY(Config, EditAnywhere, Category = "Data") FString MonsterDataFile = TEXT("Data/Monsters.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString EnemyDataFile = TEXT("Data/Enemies.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString SkillDataFile = TEXT("Data/Skills.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString AppearanceDataFile = TEXT("Data/Appearances.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString ItemDataFile = TEXT("Data/Items.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString StringDataFile = TEXT("Data/Strings.json");

	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "1")) float MaxSkillCost = 10.f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) float SkillCostPerSecond = 0.55f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) float StartingSkillCost = 3.f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) float KillCostBonus = 0.5f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0", ClampMax = "1")) float ItemDropChance = 0.35f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) int32 VictoryBaseReward = 300;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) int32 VictoryRewardPerStage = 100;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) int32 DefeatReward = 50;
	UPROPERTY(Config, EditAnywhere, Category = "Battle") FSAStatBlock CommanderStats;
	UPROPERTY(Config, EditAnywhere, Category = "Battle") ESAElement CommanderElement = ESAElement::Light;
	UPROPERTY(Config, EditAnywhere, Category = "Battle") FName CommanderAppearanceId = TEXT("commander");
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (AllowedClasses = "/Script/Engine.SkeletalMesh"))
	FSoftObjectPath CommanderSkeletalMesh;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (MetaClass = "/Script/Engine.AnimInstance"))
	FSoftClassPath CommanderAnimClass;

	UPROPERTY(Config, EditAnywhere, Category = "Profile", meta = (ClampMin = "0")) int32 StartingGems = 3600;
	UPROPERTY(Config, EditAnywhere, Category = "Profile") TArray<FName> StarterMonsterIds;
	UPROPERTY(Config, EditAnywhere, Category = "Profile", meta = (ClampMin = "1")) int32 MaxMonsterLevel = 10;
	UPROPERTY(Config, EditAnywhere, Category = "Profile", meta = (ClampMin = "0")) float StatGrowthPerLevel = 0.08f;
	UPROPERTY(Config, EditAnywhere, Category = "Profile") FString SaveSlotName = TEXT("SummonArena");
	UPROPERTY(Config, EditAnywhere, Category = "Profile") int32 SaveUserIndex = 0;

	UPROPERTY(Config, EditAnywhere, Category = "Gacha") FSAGachaRateConfig GachaRates;

	static FString ResolveContentPath(const FString& RelativePath);
};

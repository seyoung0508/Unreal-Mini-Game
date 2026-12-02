#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "SummonArena/Core/SATypes.h"
#include "SASettings.generated.h"

/**
 * 게임 수치/경로 설정 (Project Settings > Game > Summon Arena, Config/DefaultGame.ini).
 * 수치를 코드에 하드코딩하지 않고 설정으로 주입한다 (DIP, OCP).
 * 각 서브시스템(조립 루트)만 이 설정을 읽고, 규칙 클래스들은 값만 전달받는다.
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Summon Arena"))
class UNREAL_MINI_GAME_API USASettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	USASettings();

	// ---------------- Data (Content 폴더 기준 상대 경로)
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString MonsterDataFile = TEXT("Data/Monsters.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString EnemyDataFile = TEXT("Data/Enemies.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString SkillDataFile = TEXT("Data/Skills.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString AppearanceDataFile = TEXT("Data/Appearances.json");
	UPROPERTY(Config, EditAnywhere, Category = "Data") FString ItemDataFile = TEXT("Data/Items.json");

	// ---------------- Battle
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "1")) float MaxSkillCost = 10.f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) float SkillCostPerSecond = 0.55f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) float StartingSkillCost = 3.f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) float KillCostBonus = 0.5f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0", ClampMax = "1")) float ItemDropChance = 0.35f;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) int32 VictoryBaseReward = 300;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) int32 VictoryRewardPerStage = 100;
	UPROPERTY(Config, EditAnywhere, Category = "Battle", meta = (ClampMin = "0")) int32 DefeatReward = 50;
	/** 지휘관 능력치 (지휘관은 가챠 대상이 아니므로 설정에 둔다) */
	UPROPERTY(Config, EditAnywhere, Category = "Battle") FSAStatBlock CommanderStats;
	UPROPERTY(Config, EditAnywhere, Category = "Battle") ESAElement CommanderElement = ESAElement::Light;
	UPROPERTY(Config, EditAnywhere, Category = "Battle") FName CommanderAppearanceId = TEXT("commander");

	// ---------------- Profile
	UPROPERTY(Config, EditAnywhere, Category = "Profile", meta = (ClampMin = "0")) int32 StartingGems = 3600;
	/** 신규 프로필에 지급할 몬스터 (데이터 검증기가 존재 여부를 확인) */
	UPROPERTY(Config, EditAnywhere, Category = "Profile") TArray<FName> StarterMonsterIds;
	UPROPERTY(Config, EditAnywhere, Category = "Profile", meta = (ClampMin = "1")) int32 MaxMonsterLevel = 10;
	UPROPERTY(Config, EditAnywhere, Category = "Profile", meta = (ClampMin = "0")) float StatGrowthPerLevel = 0.08f;
	UPROPERTY(Config, EditAnywhere, Category = "Profile") FString SaveSlotName = TEXT("SummonArena");
	UPROPERTY(Config, EditAnywhere, Category = "Profile") int32 SaveUserIndex = 0;

	// ---------------- Gacha
	UPROPERTY(Config, EditAnywhere, Category = "Gacha") FSAGachaRateConfig GachaRates;

	/** "Data/Monsters.json" -> <Project>/Content/Data/Monsters.json */
	static FString ResolveContentPath(const FString& RelativePath);
};

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAMonsterCatalog.generated.h"

/**
 * 플레이어가 소환하는 몬스터 정의 조회 (추상).
 * 사용자(가챠, 편성, 전투)는 조회만 필요하므로 "로드" 기능은 노출하지 않는다 (ISP).
 * 데이터 출처(JSON, DataTable, 서버)는 구현 클래스가 결정한다 (DIP).
 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAMonsterCatalog : public UObject
{
	GENERATED_BODY()

public:
	virtual const FSAMonsterDefinition* FindMonster(FName Id) const
		PURE_VIRTUAL(USAMonsterCatalog::FindMonster, return nullptr;);

	virtual void GetMonstersByRarity(ESARarity Rarity, TArray<const FSAMonsterDefinition*>& OutMonsters) const
		PURE_VIRTUAL(USAMonsterCatalog::GetMonstersByRarity, );

	virtual const TArray<FSAMonsterDefinition>& GetAllMonsters() const
		PURE_VIRTUAL(USAMonsterCatalog::GetAllMonsters, static const TArray<FSAMonsterDefinition> Empty; return Empty;);
};

/** Content/Data/Monsters.json 구현 */
UCLASS()
class UNREAL_MINI_GAME_API USAJsonMonsterCatalog : public USAMonsterCatalog
{
	GENERATED_BODY()

public:
	bool LoadFromFile(const FString& FilePath, FString& OutError);
	bool LoadFromString(const FString& JsonText, FString& OutError);

	virtual const FSAMonsterDefinition* FindMonster(FName Id) const override;
	virtual void GetMonstersByRarity(ESARarity Rarity, TArray<const FSAMonsterDefinition*>& OutMonsters) const override;
	virtual const TArray<FSAMonsterDefinition>& GetAllMonsters() const override { return Data.Monsters; }

private:
	UPROPERTY()
	FSAMonsterDataFile Data;
};

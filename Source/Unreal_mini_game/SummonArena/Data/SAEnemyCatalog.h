#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAEnemyCatalog.generated.h"

/**
 * 적 정의 조회 (추상).
 * 몬스터 카탈로그와 분리: 가챠는 적 목록을 알 필요가 없고, 웨이브 생성기는 소환 풀을 알 필요가 없다 (ISP).
 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAEnemyCatalog : public UObject
{
	GENERATED_BODY()

public:
	virtual const FSAMonsterDefinition* FindEnemy(FName Id) const
		PURE_VIRTUAL(USAEnemyCatalog::FindEnemy, return nullptr;);

	virtual const TArray<FSAMonsterDefinition>& GetAllEnemies() const
		PURE_VIRTUAL(USAEnemyCatalog::GetAllEnemies, static const TArray<FSAMonsterDefinition> Empty; return Empty;);
};

/** Content/Data/Enemies.json 구현 */
UCLASS()
class UNREAL_MINI_GAME_API USAJsonEnemyCatalog : public USAEnemyCatalog
{
	GENERATED_BODY()

public:
	bool LoadFromFile(const FString& FilePath, FString& OutError);
	bool LoadFromString(const FString& JsonText, FString& OutError);

	virtual const FSAMonsterDefinition* FindEnemy(FName Id) const override;
	virtual const TArray<FSAMonsterDefinition>& GetAllEnemies() const override { return Data.Enemies; }

private:
	UPROPERTY()
	FSAEnemyDataFile Data;
};

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAGachaPoolSelector.generated.h"

class USAMonsterCatalog;

/**
 * 등급이 정해진 뒤 "어떤 몬스터"를 줄지 결정 (추상).
 * 균등 선택 / 픽업(확률업) 배너 등을 파생 클래스로 추가한다 (OCP).
 * 계약(LSP): 요청 등급 풀이 비면 낮은 등급으로 내려가 찾고, 끝내 없으면 false.
 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAGachaPoolSelector : public UObject
{
	GENERATED_BODY()

public:
	virtual bool PickMonster(ESARarity DesiredRarity, FRandomStream& Rng, FName& OutId, ESARarity& OutRarity) const
		PURE_VIRTUAL(USAGachaPoolSelector::PickMonster, return false;);
};

/** 같은 등급 안에서 균등 확률 */
UCLASS()
class UNREAL_MINI_GAME_API USAUniformPoolSelector : public USAGachaPoolSelector
{
	GENERATED_BODY()

public:
	void Initialize(const USAMonsterCatalog* InCatalog);

	virtual bool PickMonster(ESARarity DesiredRarity, FRandomStream& Rng, FName& OutId, ESARarity& OutRarity) const override;

private:
	/** 카탈로그 수명은 데이터 서브시스템이 관리하므로 약참조 */
	TWeakObjectPtr<const USAMonsterCatalog> Catalog;
};

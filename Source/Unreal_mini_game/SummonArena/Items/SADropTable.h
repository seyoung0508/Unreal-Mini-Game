#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SADropTable.generated.h"

class USAItemCatalog;

/** 드롭 여부와 아이템 종류(가중치) 결정만 담당 */
UCLASS()
class UNREAL_MINI_GAME_API USADropTable : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(const USAItemCatalog* InCatalog, float InDropChance);

	/** 드롭 없으면 nullptr */
	const FSAItemDefinition* Roll(FRandomStream& Rng) const;

private:
	TWeakObjectPtr<const USAItemCatalog> Catalog;
	float DropChance = 0.35f;
};

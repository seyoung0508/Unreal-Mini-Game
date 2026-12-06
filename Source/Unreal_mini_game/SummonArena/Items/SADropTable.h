#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SADropTable.generated.h"

class USAItemCatalog;

UCLASS()
class UNREAL_MINI_GAME_API USADropTable : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(const USAItemCatalog* InCatalog, float InDropChance);

	const FSAItemDefinition* Roll(FRandomStream& Rng) const;

private:
	TWeakObjectPtr<const USAItemCatalog> Catalog;
	float DropChance = 0.35f;
};

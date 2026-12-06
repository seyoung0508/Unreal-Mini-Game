#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAGachaPoolSelector.generated.h"

class USAMonsterCatalog;

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAGachaPoolSelector : public UObject
{
	GENERATED_BODY()

public:
	virtual bool PickMonster(ESARarity DesiredRarity, FRandomStream& Rng, FName& OutId, ESARarity& OutRarity) const
		PURE_VIRTUAL(USAGachaPoolSelector::PickMonster, return false;);
};

UCLASS()
class UNREAL_MINI_GAME_API USAUniformPoolSelector : public USAGachaPoolSelector
{
	GENERATED_BODY()

public:
	void Initialize(const USAMonsterCatalog* InCatalog);

	virtual bool PickMonster(ESARarity DesiredRarity, FRandomStream& Rng, FName& OutId, ESARarity& OutRarity) const override;

private:
	TWeakObjectPtr<const USAMonsterCatalog> Catalog;
};

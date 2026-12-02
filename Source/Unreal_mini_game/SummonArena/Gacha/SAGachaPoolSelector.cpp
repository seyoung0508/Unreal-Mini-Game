#include "SummonArena/Gacha/SAGachaPoolSelector.h"
#include "SummonArena/Data/SAMonsterCatalog.h"

void USAUniformPoolSelector::Initialize(const USAMonsterCatalog* InCatalog)
{
	Catalog = InCatalog;
}

bool USAUniformPoolSelector::PickMonster(ESARarity DesiredRarity, FRandomStream& Rng, FName& OutId, ESARarity& OutRarity) const
{
	const USAMonsterCatalog* CatalogPtr = Catalog.Get();
	if (!CatalogPtr)
	{
		return false;
	}
	for (int32 RarityValue = static_cast<int32>(DesiredRarity); RarityValue >= 0; --RarityValue)
	{
		const ESARarity Rarity = static_cast<ESARarity>(RarityValue);
		TArray<const FSAMonsterDefinition*> Pool;
		CatalogPtr->GetMonstersByRarity(Rarity, Pool);
		if (Pool.Num() > 0)
		{
			OutId = Pool[Rng.RandRange(0, Pool.Num() - 1)]->Id;
			OutRarity = Rarity;
			return true;
		}
	}
	return false;
}

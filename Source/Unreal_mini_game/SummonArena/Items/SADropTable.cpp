#include "SummonArena/Items/SADropTable.h"
#include "SummonArena/Data/SAItemCatalog.h"

void USADropTable::Initialize(const USAItemCatalog* InCatalog, float InDropChance)
{
	Catalog = InCatalog;
	DropChance = FMath::Clamp(InDropChance, 0.f, 1.f);
}

const FSAItemDefinition* USADropTable::Roll(FRandomStream& Rng) const
{
	const USAItemCatalog* CatalogPtr = Catalog.Get();
	if (!CatalogPtr || Rng.FRand() >= DropChance)
	{
		return nullptr;
	}

	const TArray<FSAItemDefinition>& Items = CatalogPtr->GetAllItems();
	float TotalWeight = 0.f;
	for (const FSAItemDefinition& Item : Items)
	{
		TotalWeight += FMath::Max(0.f, Item.DropWeight);
	}
	if (TotalWeight <= 0.f)
	{
		return nullptr;
	}

	float Pick = Rng.FRandRange(0.f, TotalWeight);
	for (const FSAItemDefinition& Item : Items)
	{
		Pick -= FMath::Max(0.f, Item.DropWeight);
		if (Pick <= 0.f && Item.DropWeight > 0.f)
		{
			return &Item;
		}
	}
	return Items.Num() > 0 ? &Items.Last() : nullptr;
}

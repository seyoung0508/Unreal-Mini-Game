#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Data/SAJsonLoader.h"

bool USAJsonMonsterCatalog::LoadFromFile(const FString& FilePath, FString& OutError)
{
	return FSAJsonLoader::LoadStruct(FilePath, Data, OutError);
}

bool USAJsonMonsterCatalog::LoadFromString(const FString& JsonText, FString& OutError)
{
	return FSAJsonLoader::ParseStruct(JsonText, Data, OutError);
}

const FSAMonsterDefinition* USAJsonMonsterCatalog::FindMonster(FName Id) const
{
	return Data.Monsters.FindByPredicate([Id](const FSAMonsterDefinition& Def) { return Def.Id == Id; });
}

void USAJsonMonsterCatalog::GetMonstersByRarity(ESARarity Rarity, TArray<const FSAMonsterDefinition*>& OutMonsters) const
{
	OutMonsters.Reset();
	for (const FSAMonsterDefinition& Def : Data.Monsters)
	{
		if (Def.Rarity == Rarity)
		{
			OutMonsters.Add(&Def);
		}
	}
}

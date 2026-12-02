#include "SummonArena/Data/SAEnemyCatalog.h"
#include "SummonArena/Data/SAJsonLoader.h"

bool USAJsonEnemyCatalog::LoadFromFile(const FString& FilePath, FString& OutError)
{
	return FSAJsonLoader::LoadStruct(FilePath, Data, OutError);
}

bool USAJsonEnemyCatalog::LoadFromString(const FString& JsonText, FString& OutError)
{
	return FSAJsonLoader::ParseStruct(JsonText, Data, OutError);
}

const FSAMonsterDefinition* USAJsonEnemyCatalog::FindEnemy(FName Id) const
{
	return Data.Enemies.FindByPredicate([Id](const FSAMonsterDefinition& Def) { return Def.Id == Id; });
}

#include "SummonArena/Data/SAItemCatalog.h"
#include "SummonArena/Data/SAJsonLoader.h"

bool USAJsonItemCatalog::LoadFromFile(const FString& FilePath, FString& OutError)
{
	return FSAJsonLoader::LoadStruct(FilePath, Data, OutError);
}

bool USAJsonItemCatalog::LoadFromString(const FString& JsonText, FString& OutError)
{
	return FSAJsonLoader::ParseStruct(JsonText, Data, OutError);
}

const FSAItemDefinition* USAJsonItemCatalog::FindItem(FName Id) const
{
	return Data.Items.FindByPredicate([Id](const FSAItemDefinition& Def) { return Def.Id == Id; });
}

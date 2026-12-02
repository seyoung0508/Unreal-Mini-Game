#include "SummonArena/Data/SAAppearanceCatalog.h"
#include "SummonArena/Data/SAJsonLoader.h"

bool USAJsonAppearanceCatalog::LoadFromFile(const FString& FilePath, FString& OutError)
{
	return FSAJsonLoader::LoadStruct(FilePath, Data, OutError);
}

bool USAJsonAppearanceCatalog::LoadFromString(const FString& JsonText, FString& OutError)
{
	return FSAJsonLoader::ParseStruct(JsonText, Data, OutError);
}

const FSAAppearanceDefinition* USAJsonAppearanceCatalog::FindAppearance(FName Id) const
{
	return Data.Appearances.FindByPredicate([Id](const FSAAppearanceDefinition& Def) { return Def.Id == Id; });
}

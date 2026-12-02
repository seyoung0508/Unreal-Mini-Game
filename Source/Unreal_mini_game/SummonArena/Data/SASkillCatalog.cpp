#include "SummonArena/Data/SASkillCatalog.h"
#include "SummonArena/Data/SAJsonLoader.h"

bool USAJsonSkillCatalog::LoadFromFile(const FString& FilePath, FString& OutError)
{
	return FSAJsonLoader::LoadStruct(FilePath, Data, OutError);
}

bool USAJsonSkillCatalog::LoadFromString(const FString& JsonText, FString& OutError)
{
	return FSAJsonLoader::ParseStruct(JsonText, Data, OutError);
}

const FSASkillDefinition* USAJsonSkillCatalog::FindSkill(FName Id) const
{
	return Data.Skills.FindByPredicate([Id](const FSASkillDefinition& Def) { return Def.Id == Id; });
}

#include "SummonArena/Core/SAText.h"

namespace
{
	TMap<FString, FString>& GetTable()
	{
		static TMap<FString, FString> Table;
		return Table;
	}
}

void SAText::SetTable(const TMap<FString, FString>& InTable)
{
	GetTable() = InTable;
}

int32 SAText::Num()
{
	return GetTable().Num();
}

FString SAText::Get(const TCHAR* Key, const TCHAR* Fallback)
{
	if (const FString* Found = GetTable().Find(Key))
	{
		return *Found;
	}
	return Fallback;
}

FString SAText::Format(const TCHAR* Key, const TCHAR* Fallback, const FStringFormatOrderedArguments& Args)
{
	return FString::Format(*Get(Key, Fallback), Args);
}

FString SAText::Element(ESAElement InElement)
{
	static const TMap<FString, FString> Defaults = {
		{ TEXT("Fire"), TEXT("불") }, { TEXT("Water"), TEXT("물") }, { TEXT("Nature"), TEXT("자연") },
		{ TEXT("Light"), TEXT("빛") }, { TEXT("Dark"), TEXT("어둠") } };
	const FString Name = SAStyle::ElementLabel(InElement);
	const FString* Default = Defaults.Find(Name);
	return Get(*(TEXT("element.") + Name), Default ? **Default : *Name);
}

FString SAText::Role(ESARole InRole)
{
	static const TMap<FString, FString> Defaults = {
		{ TEXT("Striker"), TEXT("공격형") }, { TEXT("Tank"), TEXT("탱커") },
		{ TEXT("Shooter"), TEXT("사격형") }, { TEXT("Healer"), TEXT("치유형") } };
	const FString Name = StaticEnum<ESARole>()->GetNameStringByValue(static_cast<int64>(InRole));
	const FString* Default = Defaults.Find(Name);
	return Get(*(TEXT("role.") + Name), Default ? **Default : *Name);
}

FString SAText::Rarity(ESARarity InRarity)
{
	return SAStyle::RarityLabel(InRarity);
}

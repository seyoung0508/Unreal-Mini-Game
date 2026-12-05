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
	const FString Name = SAStyle::ElementLabel(InElement);
	return Get(*(TEXT("element.") + Name), *Name);
}

FString SAText::Role(ESARole InRole)
{
	const FString Name = StaticEnum<ESARole>()->GetNameStringByValue(static_cast<int64>(InRole));
	return Get(*(TEXT("role.") + Name), *Name);
}

FString SAText::Rarity(ESARarity InRarity)
{
	return SAStyle::RarityLabel(InRarity);
}

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "UObject/UObjectHash.h"

template <typename TBase>
class TSATypeRegistry
{
public:
	void Build()
	{
		Entries.Reset();
		TArray<UClass*> Classes;
		// 베이스 클래스를 상속한 클래스를 전부 찾아서 타입 이름으로 등록했습니다.
		GetDerivedClasses(TBase::StaticClass(), Classes, true);
		for (UClass* Class : Classes)
		{
			if (!Class || Class->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists))
			{
				continue;
			}
			const TBase* DefaultObject = Class->GetDefaultObject<TBase>();
			const FName Key = DefaultObject ? DefaultObject->GetTypeKey() : NAME_None;
			if (!Key.IsNone() && !Entries.Contains(Key))
			{
				Entries.Add(Key, DefaultObject);
			}
		}
	}

	const TBase* Find(FName Key) const
	{
		const TBase* const* Found = Entries.Find(Key);
		return Found ? *Found : nullptr;
	}

	TSet<FName> GetKeys() const
	{
		TSet<FName> Keys;
		for (const TPair<FName, const TBase*>& Pair : Entries)
		{
			Keys.Add(Pair.Key);
		}
		return Keys;
	}

	int32 Num() const { return Entries.Num(); }

private:
	TMap<FName, const TBase*> Entries;
};

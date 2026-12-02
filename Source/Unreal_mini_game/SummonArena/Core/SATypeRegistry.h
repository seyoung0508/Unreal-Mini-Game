#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "UObject/UObjectHash.h"

/**
 * 타입 키 -> 전략 클래스 레지스트리 (OCP 의 핵심).
 *
 * TBase 의 모든 파생 클래스를 리플렉션으로 자동 수집하고, 각 클래스 CDO 의 GetTypeKey() 로 등록한다.
 *   새 효과 클래스 추가 = 클래스 파일 1개 작성. 등록 코드/팩토리/switch 문 수정 없음.
 * 전략 클래스들은 상태가 없도록(const 메서드만) 설계하므로 CDO 를 그대로 공유해 사용한다.
 *
 * 요구사항: TBase 는 `virtual FName GetTypeKey() const` 를 가져야 한다.
 */
template <typename TBase>
class TSATypeRegistry
{
public:
	void Build()
	{
		Entries.Reset();
		TArray<UClass*> Classes;
		GetDerivedClasses(TBase::StaticClass(), Classes, /*bRecursive*/ true);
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

	/** 키에 해당하는 공유 전략 객체 (없으면 nullptr) */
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

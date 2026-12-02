#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SATeamFormation.generated.h"

class USAMonsterRoster;

/** 출전 편성(최대 3칸)만 담당. 순서 = 스킬 키 1/2/3 */
UCLASS()
class UNREAL_MINI_GAME_API USATeamFormation : public UObject
{
	GENERATED_BODY()

public:
	static constexpr int32 MaxMembers = 3;

	/** 있으면 제외, 없으면 추가. 가득 찼거나 빈 ID 면 false */
	bool Toggle(FName Id);
	bool Contains(FName Id) const { return Members.Contains(Id); }
	int32 IndexOf(FName Id) const { return Members.IndexOfByKey(Id); }
	bool IsFull() const { return Members.Num() >= MaxMembers; }
	bool IsEmpty() const { return Members.Num() == 0; }

	const TArray<FName>& GetMembers() const { return Members; }
	/** 중복/빈 ID 제거, 최대 3개로 자름 */
	void SetMembers(const TArray<FName>& InMembers);

	/** 보유하지 않은 몬스터 제거 */
	void RemoveNotOwned(const USAMonsterRoster& Roster);

	/**
	 * 빈 칸을 후보 순서대로 채운다.
	 * 정렬 기준(등급/레벨)은 호출자가 결정 -> 편성은 카탈로그를 몰라도 됨 (DIP)
	 */
	void FillEmptySlots(const TArray<FName>& RankedCandidates);

private:
	UPROPERTY()
	TArray<FName> Members;
};

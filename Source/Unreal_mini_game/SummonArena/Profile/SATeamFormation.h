#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SATeamFormation.generated.h"

class USAMonsterRoster;

UCLASS()
class UNREAL_MINI_GAME_API USATeamFormation : public UObject
{
	GENERATED_BODY()

public:
	static constexpr int32 MaxMembers = 3;

	bool Toggle(FName Id);
	bool Contains(FName Id) const { return Members.Contains(Id); }
	int32 IndexOf(FName Id) const { return Members.IndexOfByKey(Id); }
	bool IsFull() const { return Members.Num() >= MaxMembers; }
	bool IsEmpty() const { return Members.Num() == 0; }

	const TArray<FName>& GetMembers() const { return Members; }
	void SetMembers(const TArray<FName>& InMembers);

	void RemoveNotOwned(const USAMonsterRoster& Roster);

	void FillEmptySlots(const TArray<FName>& RankedCandidates);

private:
	UPROPERTY()
	TArray<FName> Members;
};

#include "SummonArena/Profile/SATeamFormation.h"
#include "SummonArena/Profile/SAMonsterRoster.h"

bool USATeamFormation::Toggle(FName Id)
{
	if (Id.IsNone())
	{
		return false;
	}
	if (Members.Remove(Id) > 0)
	{
		return true;
	}
	if (IsFull())
	{
		return false;
	}
	Members.Add(Id);
	return true;
}

void USATeamFormation::SetMembers(const TArray<FName>& InMembers)
{
	Members.Reset();
	for (const FName& Id : InMembers)
	{
		if (!Id.IsNone() && !Members.Contains(Id) && !IsFull())
		{
			Members.Add(Id);
		}
	}
}

void USATeamFormation::RemoveNotOwned(const USAMonsterRoster& Roster)
{
	Members.RemoveAll([&Roster](const FName& Id) { return !Roster.Owns(Id); });
}

void USATeamFormation::FillEmptySlots(const TArray<FName>& RankedCandidates)
{
	for (const FName& Id : RankedCandidates)
	{
		if (IsFull())
		{
			break;
		}
		if (!Id.IsNone() && !Contains(Id))
		{
			Members.Add(Id);
		}
	}
}

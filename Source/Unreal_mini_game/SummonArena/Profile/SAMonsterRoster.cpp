#include "SummonArena/Profile/SAMonsterRoster.h"

FSARosterAddResult USAMonsterRoster::AddMonster(FName Id)
{
	FSARosterAddResult Result;
	if (Id.IsNone())
	{
		return Result;
	}

	if (FSAOwnedMonster* Existing = Owned.FindByPredicate([Id](const FSAOwnedMonster& M) { return M.Id == Id; }))
	{
		Existing->Copies++;
		Existing->Level = FMath::Min(Existing->Level + 1, MaxLevel);
		Result.bIsNew = false;
		Result.LevelAfter = Existing->Level;
		return Result;
	}

	FSAOwnedMonster NewEntry;
	NewEntry.Id = Id;
	NewEntry.Level = 1;
	NewEntry.Copies = 1;
	Owned.Add(NewEntry);

	Result.bIsNew = true;
	Result.LevelAfter = 1;
	return Result;
}

const FSAOwnedMonster* USAMonsterRoster::Find(FName Id) const
{
	return Owned.FindByPredicate([Id](const FSAOwnedMonster& M) { return M.Id == Id; });
}

void USAMonsterRoster::SetAll(const TArray<FSAOwnedMonster>& InOwned)
{
	Owned.Reset();
	for (const FSAOwnedMonster& Entry : InOwned)
	{
		if (Entry.Id.IsNone() || Owns(Entry.Id))
		{
			continue;
		}
		FSAOwnedMonster Clean = Entry;
		Clean.Level = FMath::Clamp(Clean.Level, 1, MaxLevel);
		Clean.Copies = FMath::Max(1, Clean.Copies);
		Owned.Add(Clean);
	}
}

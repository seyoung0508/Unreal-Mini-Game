#include "SummonArena/Profile/SAProfileMapper.h"
#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAMonsterRoster.h"
#include "SummonArena/Profile/SAPityTracker.h"
#include "SummonArena/Profile/SATeamFormation.h"

FSAProfileData FSAProfileMapper::Capture(const FSAProfileParts& Parts, int32 Stage)
{
	FSAProfileData Data;
	if (!Parts.IsValid())
	{
		return Data;
	}
	Data.SchemaVersion = FSAProfileData::CurrentSchemaVersion;
	Data.Gems = Parts.Wallet->GetGems();
	Data.Stage = FMath::Max(1, Stage);
	Data.Roster = Parts.Roster->GetAll();
	Data.Formation = Parts.Formation->GetMembers();
	Data.Pity = Parts.Pity->GetState();
	return Data;
}

int32 FSAProfileMapper::Apply(const FSAProfileData& Data, const FSAProfileParts& Parts)
{
	if (!Parts.IsValid())
	{
		return 1;
	}
	Parts.Wallet->SetGems(Data.Gems);
	Parts.Roster->SetAll(Data.Roster);
	Parts.Formation->SetMembers(Data.Formation);
	Parts.Formation->RemoveNotOwned(*Parts.Roster);
	Parts.Pity->SetState(Data.Pity);
	return FMath::Max(1, Data.Stage);
}

FSAProfileData FSAProfileMapper::MakeNewProfile(int32 StartingGems, const TArray<FName>& StarterMonsterIds)
{
	FSAProfileData Data;
	Data.Gems = FMath::Max(0, StartingGems);
	Data.Stage = 1;
	for (const FName& Id : StarterMonsterIds)
	{
		if (Id.IsNone() || Data.Roster.ContainsByPredicate([Id](const FSAOwnedMonster& M) { return M.Id == Id; }))
		{
			continue;
		}
		FSAOwnedMonster Owned;
		Owned.Id = Id;
		Data.Roster.Add(Owned);
		if (Data.Formation.Num() < USATeamFormation::MaxMembers)
		{
			Data.Formation.Add(Id);
		}
	}
	return Data;
}

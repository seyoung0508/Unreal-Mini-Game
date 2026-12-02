#include "SummonArena/Profile/SAProfileSubsystem.h"
#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAMonsterRoster.h"
#include "SummonArena/Profile/SAPityTracker.h"
#include "SummonArena/Profile/SAProfileMapper.h"
#include "SummonArena/Profile/SATeamFormation.h"
#include "SummonArena/Core/SALog.h"
#include "SummonArena/Core/SASettings.h"

void USAProfileSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	const USASettings* Settings = GetDefault<USASettings>();

	Wallet = NewObject<USACurrencyWallet>(this);
	Roster = NewObject<USAMonsterRoster>(this);
	Roster->Initialize(Settings->MaxMonsterLevel);
	Formation = NewObject<USATeamFormation>(this);
	PityTracker = NewObject<USAPityTracker>(this);

	USASaveGameStorage* SaveStorage = NewObject<USASaveGameStorage>(this);
	SaveStorage->Configure(Settings->SaveSlotName, Settings->SaveUserIndex);
	Storage = SaveStorage;

	if (!ReloadProfile())
	{
		ApplyNewProfile();
		SaveProfile();
	}
}

void USAProfileSubsystem::Deinitialize()
{
	SaveProfile();
	Super::Deinitialize();
}

FSAProfileParts USAProfileSubsystem::MakeParts() const
{
	FSAProfileParts Parts;
	Parts.Wallet = Wallet;
	Parts.Roster = Roster;
	Parts.Formation = Formation;
	Parts.Pity = PityTracker;
	return Parts;
}

void USAProfileSubsystem::SetStorage(TScriptInterface<ISAProfileStorage> InStorage)
{
	if (InStorage.GetInterface())
	{
		Storage = InStorage;
	}
}

bool USAProfileSubsystem::SaveProfile()
{
	ISAProfileStorage* StorageImpl = Storage.GetInterface();
	if (!StorageImpl)
	{
		return false;
	}
	return StorageImpl->SaveProfile(FSAProfileMapper::Capture(MakeParts(), Stage));
}

bool USAProfileSubsystem::ReloadProfile()
{
	ISAProfileStorage* StorageImpl = Storage.GetInterface();
	FSAProfileData Data;
	if (!StorageImpl || !StorageImpl->LoadProfile(Data))
	{
		return false;
	}
	if (Data.SchemaVersion > FSAProfileData::CurrentSchemaVersion)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("Save schema %d is newer than supported %d. Loading what is compatible."),
			Data.SchemaVersion, FSAProfileData::CurrentSchemaVersion);
	}

	Stage = FSAProfileMapper::Apply(Data, MakeParts());
	UE_LOG(LogSummonArena, Log, TEXT("Profile loaded: %d gems, %d monsters, team %d, stage %d, pity %d"),
		Wallet->GetGems(), Roster->Num(), Formation->GetMembers().Num(), Stage, PityTracker->GetPullsSinceSSR());
	NotifyProfileChanged();
	return true;
}

void USAProfileSubsystem::ApplyNewProfile()
{
	const USASettings* Settings = GetDefault<USASettings>();
	Stage = FSAProfileMapper::Apply(FSAProfileMapper::MakeNewProfile(Settings->StartingGems, Settings->StarterMonsterIds), MakeParts());
	UE_LOG(LogSummonArena, Log, TEXT("New profile created: %d gems, %d starter monsters"), Wallet->GetGems(), Roster->Num());
	NotifyProfileChanged();
}

void USAProfileSubsystem::ResetProfile()
{
	if (ISAProfileStorage* StorageImpl = Storage.GetInterface())
	{
		StorageImpl->DeleteProfile();
	}
	ApplyNewProfile();
	SaveProfile();
}

void USAProfileSubsystem::SetStage(int32 NewStage)
{
	Stage = FMath::Clamp(NewStage, 1, 999);
}

TArray<FSAOwnedMonster> USAProfileSubsystem::GetFormationMembers() const
{
	TArray<FSAOwnedMonster> Out;
	for (const FName& Id : Formation->GetMembers())
	{
		if (const FSAOwnedMonster* Owned = Roster->Find(Id))
		{
			Out.Add(*Owned);
		}
	}
	return Out;
}

int32 USAProfileSubsystem::GetGems() const
{
	return Wallet ? Wallet->GetGems() : 0;
}

int32 USAProfileSubsystem::GetPullsSinceSSR() const
{
	return PityTracker ? PityTracker->GetPullsSinceSSR() : 0;
}

void USAProfileSubsystem::GetOwnedMonsters(TArray<FSAOwnedMonster>& OutMonsters) const
{
	OutMonsters = Roster ? Roster->GetAll() : TArray<FSAOwnedMonster>();
}

void USAProfileSubsystem::GetFormationIds(TArray<FName>& OutIds) const
{
	OutIds = Formation ? Formation->GetMembers() : TArray<FName>();
}

bool USAProfileSubsystem::ToggleFormationMember(FName MonsterId)
{
	if (!Formation || !Roster || !Roster->Owns(MonsterId))
	{
		return false;
	}
	if (!Formation->Toggle(MonsterId))
	{
		return false;
	}
	SaveProfile();
	NotifyProfileChanged();
	return true;
}

int32 USAProfileSubsystem::GetMaxFormationSize() const
{
	return USATeamFormation::MaxMembers;
}

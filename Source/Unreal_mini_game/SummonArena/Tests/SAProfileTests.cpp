#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAMonsterRoster.h"
#include "SummonArena/Profile/SAPityTracker.h"
#include "SummonArena/Profile/SAProfileMapper.h"
#include "SummonArena/Profile/SAProfileStorage.h"
#include "SummonArena/Profile/SATeamFormation.h"
#include "UObject/Package.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
	constexpr EAutomationTestFlags SAProfileTestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAWalletTest, "SummonArena.Profile.Wallet", SAProfileTestFlags)
bool FSAWalletTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<USACurrencyWallet> Wallet(NewObject<USACurrencyWallet>(GetTransientPackage()));
	Wallet->SetGems(200);
	TestTrue(TEXT("Spend 120"), Wallet->TrySpend(120));
	TestFalse(TEXT("Cannot overspend"), Wallet->TrySpend(120));
	TestEqual(TEXT("80 left"), Wallet->GetGems(), 80);
	Wallet->Add(-50);
	TestEqual(TEXT("Negative add ignored"), Wallet->GetGems(), 80);
	Wallet->SetGems(-10);
	TestEqual(TEXT("Never negative"), Wallet->GetGems(), 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSARosterTest, "SummonArena.Profile.RosterDuplicateLevelUp", SAProfileTestFlags)
bool FSARosterTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<USAMonsterRoster> Roster(NewObject<USAMonsterRoster>(GetTransientPackage()));
	Roster->Initialize(3);

	TestTrue(TEXT("First copy is new"), Roster->AddMonster(TEXT("a")).bIsNew);
	const FSARosterAddResult Second = Roster->AddMonster(TEXT("a"));
	TestFalse(TEXT("Duplicate is not new"), Second.bIsNew);
	TestEqual(TEXT("Duplicate -> Lv.2"), Second.LevelAfter, 2);
	Roster->AddMonster(TEXT("a"));
	TestEqual(TEXT("Capped at max level"), Roster->AddMonster(TEXT("a")).LevelAfter, 3);
	TestEqual(TEXT("Copies counted"), Roster->Find(TEXT("a"))->Copies, 4);

	// 저장 데이터 정리: 빈 ID, 중복, 레벨 범위
	TArray<FSAOwnedMonster> Dirty;
	FSAOwnedMonster Entry;
	Entry.Id = TEXT("b"); Entry.Level = 99; Dirty.Add(Entry);
	Entry.Id = TEXT("b"); Entry.Level = 1;  Dirty.Add(Entry);
	Entry.Id = NAME_None;                   Dirty.Add(Entry);
	Roster->SetAll(Dirty);
	TestEqual(TEXT("Sanitized to one entry"), Roster->Num(), 1);
	TestEqual(TEXT("Level clamped"), Roster->Find(TEXT("b"))->Level, 3);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAFormationTest, "SummonArena.Profile.FormationMaxThree", SAProfileTestFlags)
bool FSAFormationTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<USATeamFormation> Formation(NewObject<USATeamFormation>(GetTransientPackage()));
	TestTrue(TEXT("Add 1"), Formation->Toggle(TEXT("a")));
	TestTrue(TEXT("Add 2"), Formation->Toggle(TEXT("b")));
	TestTrue(TEXT("Add 3"), Formation->Toggle(TEXT("c")));
	TestFalse(TEXT("4th rejected"), Formation->Toggle(TEXT("d")));
	TestTrue(TEXT("Remove"), Formation->Toggle(TEXT("b")));
	TestEqual(TEXT("Order kept"), Formation->IndexOf(TEXT("c")), 1);

	Formation->SetMembers({ TEXT("x"), TEXT("x"), TEXT("y"), TEXT("z"), TEXT("w") });
	TestEqual(TEXT("SetMembers dedups and caps at 3"), Formation->GetMembers().Num(), 3);

	TStrongObjectPtr<USAMonsterRoster> Roster(NewObject<USAMonsterRoster>(GetTransientPackage()));
	Roster->AddMonster(TEXT("x"));
	Formation->RemoveNotOwned(*Roster);
	TestEqual(TEXT("Unowned removed"), Formation->GetMembers().Num(), 1);

	Formation->FillEmptySlots({ TEXT("x"), TEXT("p"), TEXT("q"), TEXT("r") });
	TestEqual(TEXT("Filled to 3"), Formation->GetMembers().Num(), 3);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSAProfileRoundTripTest, "SummonArena.Profile.SaveLoadRoundTrip", SAProfileTestFlags)
bool FSAProfileRoundTripTest::RunTest(const FString& Parameters)
{
	UObject* Outer = GetTransientPackage();
	TStrongObjectPtr<USACurrencyWallet> Wallet(NewObject<USACurrencyWallet>(Outer));
	TStrongObjectPtr<USAMonsterRoster> Roster(NewObject<USAMonsterRoster>(Outer));
	TStrongObjectPtr<USATeamFormation> Formation(NewObject<USATeamFormation>(Outer));
	TStrongObjectPtr<USAPityTracker> Pity(NewObject<USAPityTracker>(Outer));
	TStrongObjectPtr<USAMemoryProfileStorage> Storage(NewObject<USAMemoryProfileStorage>(Outer));

	FSAProfileParts Parts;
	Parts.Wallet = Wallet.Get();
	Parts.Roster = Roster.Get();
	Parts.Formation = Formation.Get();
	Parts.Pity = Pity.Get();

	// 신규 프로필
	const FSAProfileData NewData = FSAProfileMapper::MakeNewProfile(3600, { TEXT("pebble_golem"), TEXT("bubble_slime") });
	TestEqual(TEXT("New profile stage"), FSAProfileMapper::Apply(NewData, Parts), 1);
	TestEqual(TEXT("Starting gems"), Wallet->GetGems(), 3600);
	TestEqual(TEXT("Starter monsters owned"), Roster->Num(), 2);
	TestEqual(TEXT("Starters in formation"), Formation->GetMembers().Num(), 2);

	// 진행 후 저장
	Wallet->TrySpend(1200);
	Roster->AddMonster(TEXT("pebble_golem"));
	FSAPityState PityState;
	PityState.PullsSinceSSR = 37;
	PityState.TotalPulls = 40;
	Pity->SetState(PityState);
	TestTrue(TEXT("Saved"), Storage->SaveProfile(FSAProfileMapper::Capture(Parts, 4)));

	// 초기화 후 로드
	FSAProfileMapper::Apply(FSAProfileData(), Parts);
	TestEqual(TEXT("Cleared"), Roster->Num(), 0);

	FSAProfileData Loaded;
	TestTrue(TEXT("Loaded"), Storage->LoadProfile(Loaded));
	const int32 Stage = FSAProfileMapper::Apply(Loaded, Parts);
	TestEqual(TEXT("Gems restored"), Wallet->GetGems(), 2400);
	TestEqual(TEXT("Stage restored"), Stage, 4);
	TestEqual(TEXT("Roster restored"), Roster->Num(), 2);
	TestEqual(TEXT("Level restored"), Roster->Find(TEXT("pebble_golem"))->Level, 2);
	TestEqual(TEXT("Formation restored"), Formation->GetMembers().Num(), 2);
	TestEqual(TEXT("Pity restored"), Pity->GetPullsSinceSSR(), 37);
	TestEqual(TEXT("Total pulls restored"), Pity->GetTotalPulls(), 40);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS

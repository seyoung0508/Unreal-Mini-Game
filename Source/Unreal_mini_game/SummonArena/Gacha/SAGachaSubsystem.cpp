#include "SummonArena/Gacha/SAGachaSubsystem.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/Gacha/SAGachaPoolSelector.h"
#include "SummonArena/Gacha/SAGachaRateTable.h"
#include "SummonArena/Gacha/SAGachaRoller.h"
#include "SummonArena/Data/SADataSubsystem.h"
#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAPityTracker.h"
#include "SummonArena/Profile/SAProfileSubsystem.h"
#include "SummonArena/Core/SALog.h"
#include "SummonArena/Core/SASettings.h"
#include "Engine/GameInstance.h"
#include "HAL/PlatformTime.h"

#define LOCTEXT_NAMESPACE "SummonArenaGacha"

void USAGachaSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	USADataSubsystem* Data = Collection.InitializeDependency<USADataSubsystem>();
	USAProfileSubsystem* Profile = Collection.InitializeDependency<USAProfileSubsystem>();

	USAConfigGachaRates* ConfigRates = NewObject<USAConfigGachaRates>(this);
	ConfigRates->Configure(GetDefault<USASettings>()->GachaRates);
	Rates = ConfigRates;

	Roller = NewObject<USAGachaRoller>(this);
	Roller->Initialize(Rates);

	USAUniformPoolSelector* UniformSelector = NewObject<USAUniformPoolSelector>(this);
	UniformSelector->Initialize(Data ? Data->GetMonsterCatalog() : nullptr);
	Selector = UniformSelector;

	FSAGachaDependencies Dependencies;
	if (Profile)
	{
		Dependencies.Wallet = Profile->GetWallet();
		Dependencies.Roster = Profile->GetRoster();
		Dependencies.Pity = Profile->GetPityTracker();
	}
	Dependencies.Roller = Roller;
	Dependencies.Selector = Selector;
	Dependencies.Rates = Rates;

	Transaction = NewObject<USAGachaTransaction>(this);
	Transaction->Initialize(Dependencies);
	if (!Dependencies.IsValid())
	{
		UE_LOG(LogSummonArena, Error, TEXT("Gacha subsystem initialized with missing dependencies."));
	}

	Rng.Initialize(static_cast<int32>(FPlatformTime::Cycles()));
}

int32 USAGachaSubsystem::GetPullCost(int32 Count) const
{
	return Transaction ? Transaction->GetCost(Count) : 0;
}

bool USAGachaSubsystem::TryPull(int32 Count, TArray<FSAGachaResult>& OutResults, FText& OutError)
{
	USAProfileSubsystem* Profile = GetGameInstance() ? GetGameInstance()->GetSubsystem<USAProfileSubsystem>() : nullptr;
	if (!Transaction || !Profile)
	{
		OutError = DescribeError(ESAGachaError::NotInitialized, 0, 0);
		return false;
	}

	const ESAGachaError Error = Transaction->Execute(Count, Rng, OutResults);
	if (Error != ESAGachaError::None)
	{
		OutError = DescribeError(Error, GetPullCost(Count), Profile->GetWallet()->GetGems());
		return false;
	}

	Profile->SaveProfile();
	Profile->NotifyProfileChanged();
	OnGachaPulled.Broadcast(OutResults);
	UE_LOG(LogSummonArena, Log, TEXT("Gacha x%d done. Pity %d, gems %d"),
		Count, Profile->GetPityTracker()->GetPullsSinceSSR(), Profile->GetWallet()->GetGems());
	return true;
}

float USAGachaSubsystem::GetRarityRate(ESARarity Rarity) const
{
	return Rates ? Rates->GetRate(Rarity) : 0.f;
}

int32 USAGachaSubsystem::GetHardPity() const
{
	return Rates ? Rates->GetHardPity() : 0;
}

FText USAGachaSubsystem::DescribeError(ESAGachaError Error, int32 Cost, int32 OwnedGems)
{
	switch (Error)
	{
	case ESAGachaError::None:
		return FText::GetEmpty();
	case ESAGachaError::NotEnoughGems:
		return FText::FromString(SAText::Format(TEXT("error.not_enough_gems"), TEXT("보석이 부족합니다 (필요 {0}, 보유 {1})"), { Cost, OwnedGems }));
	case ESAGachaError::InvalidCount:
		return FText::FromString(SAText::Get(TEXT("error.invalid_count"), TEXT("잘못된 소환 횟수입니다.")));
	case ESAGachaError::PoolEmpty:
		return FText::FromString(SAText::Get(TEXT("error.pool_empty"), TEXT("소환할 수 있는 몬스터가 없습니다.")));
	case ESAGachaError::NotInitialized:
	default:
		return FText::FromString(SAText::Get(TEXT("error.not_ready"), TEXT("소환 시스템이 준비되지 않았습니다.")));
	}
}

#undef LOCTEXT_NAMESPACE

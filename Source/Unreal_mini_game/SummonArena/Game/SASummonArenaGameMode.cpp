#include "SummonArena/Game/SASummonArenaGameMode.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/Battle/SABattleSession.h"
#include "SummonArena/Battle/SABattleTypes.h"
#include "SummonArena/Data/SADataSubsystem.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/FX/SAProceduralFxSubsystem.h"
#include "SummonArena/Gacha/SAGachaSubsystem.h"
#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAMonsterRoster.h"
#include "SummonArena/Profile/SAProfileSubsystem.h"
#include "SummonArena/Profile/SATeamFormation.h"
#include "SummonArena/Skills/SAStrategyRegistrySubsystem.h"
#include "SummonArena/UI/SAScreenRouter.h"
#include "SummonArena/World/SAArenaBuilder.h"
#include "SummonArena/World/SALobbyStage.h"
#include "SummonArena/Core/SALog.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "TimerManager.h"

#define LOCTEXT_NAMESPACE "SummonArenaFlow"

namespace
{
	constexpr float GResultScreenDelay = 2.f;
}

ASASummonArenaGameMode::ASASummonArenaGameMode()
{
	DefaultPawnClass = nullptr;
	HUDClass = AHUD::StaticClass();
	PlayerControllerClass = APlayerController::StaticClass();
}

USAProfileSubsystem* ASASummonArenaGameMode::GetProfile() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<USAProfileSubsystem>() : nullptr;
}

USAGachaSubsystem* ASASummonArenaGameMode::GetGacha() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<USAGachaSubsystem>() : nullptr;
}

const USADataSubsystem* ASASummonArenaGameMode::GetData() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<USADataSubsystem>() : nullptr;
}

APlayerController* ASASummonArenaGameMode::GetPlayer() const
{
	return GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
}

void ASASummonArenaGameMode::BeginPlay()
{
	Super::BeginPlay();
	// 월드 BeginPlay 디스패치가 끝난 다음 틱에 생성 -> 스폰한 액터의 BeginPlay 가 즉시 호출됨
	GetWorldTimerManager().SetTimerForNextTick(this, &ASASummonArenaGameMode::BootstrapWorld);
}

void ASASummonArenaGameMode::BootstrapWorld()
{
	UWorld* World = GetWorld();
	UGameInstance* GameInstance = GetGameInstance();
	const USADataSubsystem* Data = GetData();
	USAProfileSubsystem* Profile = GetProfile();
	USAGachaSubsystem* Gacha = GetGacha();
	USAProceduralFxSubsystem* FxSubsystem = World ? World->GetSubsystem<USAProceduralFxSubsystem>() : nullptr;
	if (!World || !GameInstance || !Data || !Profile || !Gacha || !FxSubsystem)
	{
		UE_LOG(LogSummonArena, Error, TEXT("Bootstrap failed: missing subsystems."));
		return;
	}

	// ---- 월드 액터 ----
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Arena = World->SpawnActor<ASAArenaBuilder>(ASAArenaBuilder::StaticClass(), FTransform::Identity, Params);
	Session = World->SpawnActor<ASABattleSession>(ASABattleSession::StaticClass(), FTransform::Identity, Params);
	LobbyStage = World->SpawnActor<ASALobbyStage>(ASALobbyStage::StaticClass(), FTransform(ASALobbyStage::StageOrigin), Params);
	if (!Arena || !Session || !LobbyStage)
	{
		UE_LOG(LogSummonArena, Error, TEXT("Bootstrap failed: could not spawn world actors."));
		return;
	}

	const TScriptInterface<ISAFxService> Fx(FxSubsystem);
	const TScriptInterface<ISAFloatingTextService> Text(FxSubsystem);

	// ---- 전투 의존성 ----
	FSABattleDependencies Battle;
	Battle.Monsters = Data->GetMonsterCatalog();
	Battle.Enemies = Data->GetEnemyCatalog();
	Battle.Skills = Data->GetSkillCatalog();
	Battle.Appearances = Data->GetAppearanceCatalog();
	Battle.Items = Data->GetItemCatalog();
	Battle.Strategies = GameInstance->GetSubsystem<USAStrategyRegistrySubsystem>();
	Battle.Fx = Fx;
	Battle.Text = Text;
	Battle.SpawnPoints = TScriptInterface<ISASpawnPointProvider>(Arena.Get());
	if (!Battle.IsValid())
	{
		UE_LOG(LogSummonArena, Error, TEXT("Battle dependencies are incomplete."));
		return;
	}
	Session->SetDependencies(Battle);
	Session->OnBattleFinished.AddUObject(this, &ASASummonArenaGameMode::HandleBattleFinished);

	// ---- 로비 연출 ----
	LobbyStage->Configure(Data->GetMonsterCatalog(), Data->GetAppearanceCatalog(), Fx, Text);

	// ---- 화면 ----
	FSAScreenContext Screens;
	Screens.Flow = TScriptInterface<ISAGameFlow>(this);
	Screens.Profile = TScriptInterface<ISAProfileReader>(Profile);
	Screens.Formation = TScriptInterface<ISAFormationEditor>(Profile);
	Screens.Gacha = TScriptInterface<ISAGachaInfo>(Gacha);
	Screens.Monsters = Data->GetMonsterCatalog();
	Screens.Skills = Data->GetSkillCatalog();
	ScreenRouter = NewObject<USAScreenRouter>(this);
	ScreenRouter->Initialize(GetPlayer(), Screens);

	UE_LOG(LogSummonArena, Log, TEXT("World bootstrapped."));
	EnterLobby();
}

void ASASummonArenaGameMode::EnterLobby()
{
	GetWorldTimerManager().ClearTimer(ResultTimer);
	if (Session)
	{
		Session->Cleanup();
	}
	State = ESAFlowState::Lobby;

	if (USAProfileSubsystem* Profile = GetProfile())
	{
		LobbyStage->ShowFormation(Profile->GetFormationMembers());
	}
	LobbyStage->ActivateCamera(GetPlayer(), 0.6f);
	ScreenRouter->ShowLobby();
}

bool ASASummonArenaGameMode::RequestPull(int32 Count, FText& OutError)
{
	USAGachaSubsystem* Gacha = GetGacha();
	if (State != ESAFlowState::Lobby || !Gacha || !LobbyStage || !ScreenRouter)
	{
		OutError = FText::FromString(SAText::Get(TEXT("error.cannot_summon"), TEXT("Cannot summon right now.")));
		return false;
	}

	TArray<FSAGachaResult> Results;
	if (!Gacha->TryPull(Count, Results, OutError))
	{
		return false;
	}

	// UI 를 숨기고 빛기둥 연출 -> 끝나면 결과 카드 화면
	State = ESAFlowState::Summoning;
	ScreenRouter->ClearScreen(ESAInputMode::None);
	LobbyStage->PlaySummonPresentation(Results, FSimpleDelegate::CreateWeakLambda(this, [this, Results]()
	{
		if (State == ESAFlowState::Summoning)
		{
			State = ESAFlowState::GachaResult;
			ScreenRouter->ShowGachaResults(Results);
		}
	}));
	return true;
}

void ASASummonArenaGameMode::RequestOpenFormation()
{
	if (State != ESAFlowState::Lobby)
	{
		return;
	}
	State = ESAFlowState::Formation;
	ScreenRouter->ShowFormation();
}

TArray<FName> ASASummonArenaGameMode::RankRosterForAutoFill() const
{
	TArray<FName> Ranked;
	const USAProfileSubsystem* Profile = GetProfile();
	const USADataSubsystem* Data = GetData();
	const USAMonsterCatalog* Catalog = Data ? Data->GetMonsterCatalog() : nullptr;
	if (!Profile || !Catalog)
	{
		return Ranked;
	}
	TArray<FSAOwnedMonster> Owned = Profile->GetRoster()->GetAll();
	Owned.Sort([Catalog](const FSAOwnedMonster& A, const FSAOwnedMonster& B)
	{
		const FSAMonsterDefinition* DA = Catalog->FindMonster(A.Id);
		const FSAMonsterDefinition* DB = Catalog->FindMonster(B.Id);
		const int32 RA = DA ? static_cast<int32>(DA->Rarity) : -1;
		const int32 RB = DB ? static_cast<int32>(DB->Rarity) : -1;
		return RA != RB ? RA > RB : A.Level > B.Level;
	});
	for (const FSAOwnedMonster& Monster : Owned)
	{
		Ranked.Add(Monster.Id);
	}
	return Ranked;
}

void ASASummonArenaGameMode::RequestStartBattle()
{
	USAProfileSubsystem* Profile = GetProfile();
	APlayerController* PC = GetPlayer();
	if (State != ESAFlowState::Lobby || !Profile || !PC || !Session)
	{
		return;
	}

	// 편성이 비어 있으면 등급/레벨 순 자동 편성
	USATeamFormation* Formation = Profile->GetFormation();
	if (Formation->IsEmpty())
	{
		Formation->FillEmptySlots(RankRosterForAutoFill());
		Profile->SaveProfile();
	}

	FSABattleSetup Setup;
	Setup.Stage = Profile->GetStage();
	Setup.Team = Profile->GetFormationMembers();
	Setup.PlayerController = PC;
	LastBattleStage = Setup.Stage;

	if (!Session->StartBattle(Setup))
	{
		return;
	}
	State = ESAFlowState::Battle;
	ScreenRouter->ShowBattleHUD(TScriptInterface<ISABattleStatus>(Session.Get()), TScriptInterface<ISABattleCommands>(Session.Get()));
}

void ASASummonArenaGameMode::HandleBattleFinished(bool bVictory, int32 Reward)
{
	if (USAProfileSubsystem* Profile = GetProfile())
	{
		Profile->GetWallet()->Add(Reward);
		if (bVictory)
		{
			Profile->AdvanceStage();
		}
		Profile->SaveProfile();
		Profile->NotifyProfileChanged();
	}
	State = ESAFlowState::BattleResult;

	// 승리/패배 연출을 잠시 보여준 뒤 결과 화면
	const int32 Stage = LastBattleStage;
	GetWorldTimerManager().SetTimer(ResultTimer, FTimerDelegate::CreateWeakLambda(this, [this, bVictory, Reward, Stage]()
	{
		if (State == ESAFlowState::BattleResult)
		{
			ScreenRouter->ShowBattleResult(bVictory, Reward, Stage);
		}
	}), GResultScreenDelay, false);
}

void ASASummonArenaGameMode::RequestReturnToLobby()
{
	const bool bAllowed = State == ESAFlowState::GachaResult || State == ESAFlowState::Formation || State == ESAFlowState::BattleResult;
	if (bAllowed)
	{
		EnterLobby();
	}
}

void ASASummonArenaGameMode::RequestResetProfile()
{
	if (State != ESAFlowState::Lobby)
	{
		return;
	}
	if (USAProfileSubsystem* Profile = GetProfile())
	{
		Profile->ResetProfile();
	}
	EnterLobby();
}

void ASASummonArenaGameMode::RequestQuit()
{
	if (USAProfileSubsystem* Profile = GetProfile())
	{
		Profile->SaveProfile();
	}
	UKismetSystemLibrary::QuitGame(this, GetPlayer(), EQuitPreference::Quit, false);
}

#undef LOCTEXT_NAMESPACE

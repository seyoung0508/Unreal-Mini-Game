#include "SummonArena/Game/SASummonArenaGameMode.h"
#include "SummonArena/Game/SABattleDebugHUD.h"
#include "SummonArena/Battle/SABattleSession.h"
#include "SummonArena/Battle/SABattleTypes.h"
#include "SummonArena/Data/SADataSubsystem.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/FX/SAProceduralFxSubsystem.h"
#include "SummonArena/Profile/SACurrencyWallet.h"
#include "SummonArena/Profile/SAMonsterRoster.h"
#include "SummonArena/Profile/SAProfileSubsystem.h"
#include "SummonArena/Profile/SATeamFormation.h"
#include "SummonArena/Skills/SAStrategyRegistrySubsystem.h"
#include "SummonArena/World/SAArenaBuilder.h"
#include "SummonArena/Core/SALog.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

ASASummonArenaGameMode::ASASummonArenaGameMode()
{
	DefaultPawnClass = nullptr;
	HUDClass = ASABattleDebugHUD::StaticClass();
	PlayerControllerClass = APlayerController::StaticClass();
}

void ASASummonArenaGameMode::BeginPlay()
{
	Super::BeginPlay();
	// 월드의 BeginPlay 디스패치가 끝난 다음 틱에 생성 -> 스폰한 액터의 BeginPlay 가 즉시 호출됨
	GetWorldTimerManager().SetTimerForNextTick(this, &ASASummonArenaGameMode::BootstrapWorld);
}

void ASASummonArenaGameMode::BootstrapWorld()
{
	UWorld* World = GetWorld();
	UGameInstance* GameInstance = GetGameInstance();
	if (!World || !GameInstance)
	{
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Arena = World->SpawnActor<ASAArenaBuilder>(ASAArenaBuilder::StaticClass(), FTransform::Identity, Params);
	Session = World->SpawnActor<ASABattleSession>(ASABattleSession::StaticClass(), FTransform::Identity, Params);
	if (!Arena || !Session)
	{
		UE_LOG(LogSummonArena, Error, TEXT("Failed to spawn arena or battle session."));
		return;
	}

	// ---- 의존성 조립 (구체 서브시스템 -> 추상/인터페이스) ----
	const USADataSubsystem* Data = GameInstance->GetSubsystem<USADataSubsystem>();
	USAProceduralFxSubsystem* FxSubsystem = World->GetSubsystem<USAProceduralFxSubsystem>();

	FSABattleDependencies Dependencies;
	if (Data)
	{
		Dependencies.Monsters = Data->GetMonsterCatalog();
		Dependencies.Enemies = Data->GetEnemyCatalog();
		Dependencies.Skills = Data->GetSkillCatalog();
		Dependencies.Appearances = Data->GetAppearanceCatalog();
		Dependencies.Items = Data->GetItemCatalog();
	}
	Dependencies.Strategies = GameInstance->GetSubsystem<USAStrategyRegistrySubsystem>();
	Dependencies.Fx = TScriptInterface<ISAFxService>(FxSubsystem);
	Dependencies.Text = TScriptInterface<ISAFloatingTextService>(FxSubsystem);
	Dependencies.SpawnPoints = TScriptInterface<ISASpawnPointProvider>(Arena.Get());

	if (!Dependencies.IsValid())
	{
		UE_LOG(LogSummonArena, Error, TEXT("Battle dependencies are incomplete."));
		return;
	}

	Session->SetDependencies(Dependencies);
	Session->OnBattleFinished.AddUObject(this, &ASASummonArenaGameMode::HandleBattleFinished);

	if (APlayerController* PC = World->GetFirstPlayerController())
	{
		if (ASABattleDebugHUD* Hud = Cast<ASABattleDebugHUD>(PC->GetHUD()))
		{
			Hud->SetStatusSource(TScriptInterface<ISABattleStatus>(Session.Get()));
		}
	}
	StartNextBattle();
}

TArray<FName> ASASummonArenaGameMode::RankRosterForAutoFill() const
{
	const USAProfileSubsystem* Profile = GetGameInstance()->GetSubsystem<USAProfileSubsystem>();
	const USADataSubsystem* Data = GetGameInstance()->GetSubsystem<USADataSubsystem>();
	TArray<FName> Ranked;
	if (!Profile || !Data || !Data->GetMonsterCatalog())
	{
		return Ranked;
	}
	const USAMonsterCatalog* Catalog = Data->GetMonsterCatalog();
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

void ASASummonArenaGameMode::StartNextBattle()
{
	USAProfileSubsystem* Profile = GetGameInstance()->GetSubsystem<USAProfileSubsystem>();
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!Profile || !PC || !Session)
	{
		return;
	}

	// 편성이 비어 있으면 등급/레벨 순으로 자동 편성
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

	if (ASABattleDebugHUD* Hud = Cast<ASABattleDebugHUD>(PC->GetHUD()))
	{
		Hud->SetMessage(FString(), FLinearColor::White);
	}
	PC->SetInputMode(FInputModeGameOnly());
	PC->bShowMouseCursor = false;
	Session->StartBattle(Setup);
}

void ASASummonArenaGameMode::HandleBattleFinished(bool bVictory, int32 Reward)
{
	USAProfileSubsystem* Profile = GetGameInstance()->GetSubsystem<USAProfileSubsystem>();
	if (Profile)
	{
		Profile->GetWallet()->Add(Reward);
		if (bVictory)
		{
			Profile->AdvanceStage();
		}
		Profile->SaveProfile();
		Profile->NotifyProfileChanged();
	}

	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (ASABattleDebugHUD* Hud = Cast<ASABattleDebugHUD>(PC->GetHUD()))
		{
			const FString Text = FString::Printf(TEXT("%s  +%d gems  (next: stage %d)"),
				bVictory ? TEXT("VICTORY!") : TEXT("DEFEAT"), Reward, Profile ? Profile->GetStage() : 1);
			Hud->SetMessage(Text, bVictory ? FLinearColor(1.f, 0.82f, 0.3f) : FLinearColor(1.f, 0.35f, 0.3f));
		}
	}
	GetWorldTimerManager().SetTimer(NextBattleTimer, this, &ASASummonArenaGameMode::StartNextBattle, 5.f, false);
}

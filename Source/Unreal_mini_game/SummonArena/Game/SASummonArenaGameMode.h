#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SummonArena/UI/SAUIInterfaces.h"
#include "SASummonArenaGameMode.generated.h"

class ASAArenaBuilder;
class ASABattleSession;
class ASALobbyStage;
class USAScreenRouter;
class USAProfileSubsystem;
class USAGachaSubsystem;
class USADataSubsystem;

UENUM(BlueprintType)
enum class ESAFlowState : uint8
{
	Boot,
	Lobby,
	Summoning,
	GachaResult,
	Formation,
	Battle,
	BattleResult
};

/**
 * 조립 루트(Composition Root) + 게임 흐름 상태 머신.
 *
 *   Boot -> Lobby -> (Summoning -> GachaResult) -> Lobby
 *                 -> Formation -> Lobby
 *                 -> Battle -> BattleResult -> Lobby
 *
 * 실제 일은 모두 위임한다: 화면 = ScreenRouter, 연출 = LobbyStage, 전투 = BattleSession,
 * 규칙/데이터 = 서브시스템. 여기서는 "언제 누구에게 시킬지"와 "의존성 연결"만 담당한다 (Mediator).
 * UI 는 ISAGameFlow 로만 이 클래스에 요청하며, 상태에 맞지 않는 요청은 여기서 거절된다.
 */
UCLASS()
class UNREAL_MINI_GAME_API ASASummonArenaGameMode : public AGameModeBase, public ISAGameFlow
{
	GENERATED_BODY()

public:
	ASASummonArenaGameMode();

	virtual void BeginPlay() override;
	/** 기본 폰을 스폰하지 않는다 (전투 세션이 지휘관을 Possess) */
	virtual void RestartPlayer(AController* NewPlayer) override {}

	// ISAGameFlow
	virtual bool RequestPull(int32 Count, FText& OutError) override;
	virtual void RequestOpenFormation() override;
	virtual void RequestStartBattle() override;
	virtual void RequestReturnToLobby() override;
	virtual void RequestResetProfile() override;
	virtual void RequestQuit() override;

	ESAFlowState GetFlowState() const { return State; }

private:
	void BootstrapWorld();
	void EnterLobby();
	void HandleBattleFinished(bool bVictory, int32 Reward);
	TArray<FName> RankRosterForAutoFill() const;

	USAProfileSubsystem* GetProfile() const;
	USAGachaSubsystem* GetGacha() const;
	const USADataSubsystem* GetData() const;
	APlayerController* GetPlayer() const;

	UPROPERTY() TObjectPtr<ASAArenaBuilder> Arena;
	UPROPERTY() TObjectPtr<ASABattleSession> Session;
	UPROPERTY() TObjectPtr<ASALobbyStage> LobbyStage;
	UPROPERTY() TObjectPtr<USAScreenRouter> ScreenRouter;

	ESAFlowState State = ESAFlowState::Boot;
	int32 LastBattleStage = 1;
	FTimerHandle ResultTimer;
};

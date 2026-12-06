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

UCLASS()
class UNREAL_MINI_GAME_API ASASummonArenaGameMode : public AGameModeBase, public ISAGameFlow
{
	GENERATED_BODY()

public:
	ASASummonArenaGameMode();

	virtual void BeginPlay() override;
	virtual void RestartPlayer(AController* NewPlayer) override {}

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

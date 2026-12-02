#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SASummonArenaGameMode.generated.h"

class ASAArenaBuilder;
class ASABattleSession;

/**
 * 2차 개발 단계의 조립 루트(Composition Root).
 *  - 월드 생성(아레나) + 전투 세션 생성 + 의존성(카탈로그/전략/FX/스폰포인트) 주입
 *  - 프로필 편성으로 전투 시작 -> 결과를 프로필에 반영(젬, 스테이지) -> 저장 -> 다음 전투
 * 로비/가챠 UI 는 3차 개발에서 이 흐름 앞에 추가된다.
 */
UCLASS()
class UNREAL_MINI_GAME_API ASASummonArenaGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASASummonArenaGameMode();

	virtual void BeginPlay() override;
	/** 기본 폰을 스폰하지 않는다 (전투 세션이 지휘관을 Possess) */
	virtual void RestartPlayer(AController* NewPlayer) override {}

private:
	void BootstrapWorld();
	void StartNextBattle();
	void HandleBattleFinished(bool bVictory, int32 Reward);
	TArray<FName> RankRosterForAutoFill() const;

	UPROPERTY() TObjectPtr<ASAArenaBuilder> Arena;
	UPROPERTY() TObjectPtr<ASABattleSession> Session;

	FTimerHandle NextBattleTimer;
};

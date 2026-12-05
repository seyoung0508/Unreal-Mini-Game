#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Battle/SABattleTypes.h"
#include "SummonArena/Battle/SABattleRuleEvaluator.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/Skills/SASkillExecutor.h"
#include "SABattleSession.generated.h"

class ASAUnit;
class ASACommander;
class ASAItemPickup;
class USADamageFormula;
class USAWaveComposer;
class USAWaveDirector;
class USACombatantRegistry;
class USABattleCostPool;
class USABattleRewards;
class USADropTable;
class USAUnitFactory;

DECLARE_MULTICAST_DELEGATE_TwoParams(FSAOnBattleFinished, bool /*bVictory*/, int32 /*RewardGems*/);

/**
 * 전투 1판의 생명주기를 "조율"한다 (Mediator).
 *   스폰 -> UnitFactory / 웨이브 타이밍 -> WaveDirector / 웨이브 구성 -> WaveComposer
 *   코스트 -> SkillCostPool / 보상 -> BattleRewards / 승패 -> RuleEvaluator / 드롭 -> DropTable
 *   스킬·아이템 실행 -> SkillExecutor
 * 외부에는 ISABattleCommands(지휘관 입력) 와 ISABattleStatus(HUD) 로만 노출된다 (ISP).
 * 공식/웨이브/규칙은 기본 서브오브젝트로 생성되어 파생 클래스에서 교체할 수 있다 (OCP, DIP).
 */
UCLASS()
class UNREAL_MINI_GAME_API ASABattleSession : public AActor, public ISABattleCommands, public ISABattleStatus
{
	GENERATED_BODY()

public:
	ASABattleSession();

	virtual void Tick(float DeltaSeconds) override;

	void SetDependencies(const FSABattleDependencies& InDependencies);
	bool StartBattle(const FSABattleSetup& Setup);
	void Cleanup();

	FSAOnBattleFinished OnBattleFinished;

	// ISABattleCommands
	virtual bool TryActivateTeamSkill(int32 SlotIndex) override;

	// ISABattleStatus
	virtual bool IsBattleRunning() const override { return bRunning; }
	virtual int32 GetStage() const override { return Stage; }
	virtual int32 GetCurrentWave() const override;
	virtual int32 GetTotalWaves() const override;
	virtual int32 GetEnemiesRemaining() const override;
	virtual float GetCurrentCost() const override;
	virtual float GetMaxCost() const override;
	virtual float GetCommanderHealthPercent() const override;
	virtual int32 GetBonusGems() const override;
	virtual void GetTeamSlots(TArray<FSATeamSlotView>& OutSlots) const override;

private:
	void SpawnNextWave();
	void HandleCombatantDeath(AActor* DeadActor);
	void HandleItemCollected(const FSAItemDefinition& Item, AActor* Collector);
	void TryDropItem(const FVector& Location);
	void EvaluateOutcome();
	void FinishBattle(bool bVictory);
	FSASkillContext MakeContext(AActor* Caster, ESATeam Team, float Attack, float CritChance, ESAElement Element);
	void PlayFx(ESAFxPreset Preset, const FVector& Location, const FLinearColor& Color, float Scale = 1.f) const;
	void ShowBanner(const FString& Message, const FLinearColor& Color, float Scale) const;

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;

	// 교체 가능한 규칙 (기본 서브오브젝트)
	UPROPERTY(VisibleAnywhere) TObjectPtr<USADamageFormula> DamageFormula;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWaveComposer> WaveComposer;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USABattleRuleEvaluator> RuleEvaluator;

	// 전투 상태 담당 객체
	UPROPERTY() TObjectPtr<USAWaveDirector> WaveDirector;
	UPROPERTY() TObjectPtr<USACombatantRegistry> Combatants;
	UPROPERTY() TObjectPtr<USABattleCostPool> CostPool;
	UPROPERTY() TObjectPtr<USABattleRewards> Rewards;
	UPROPERTY() TObjectPtr<USADropTable> DropTable;
	UPROPERTY() TObjectPtr<USAUnitFactory> UnitFactory;

	UPROPERTY() TArray<TObjectPtr<ASAUnit>> Allies;
	UPROPERTY() TArray<TObjectPtr<ASAUnit>> Enemies;
	UPROPERTY() TObjectPtr<ASACommander> Commander;
	TArray<TWeakObjectPtr<ASAItemPickup>> Pickups;
	TWeakObjectPtr<APlayerController> OwningController;

	FSABattleDependencies Dependencies;
	FSASkillExecutor Executor;
	FRandomStream Rng;
	int32 Stage = 1;
	float KillCostBonus = 0.5f;
	bool bRunning = false;
};

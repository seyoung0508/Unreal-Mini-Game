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

DECLARE_MULTICAST_DELEGATE_TwoParams(FSAOnBattleFinished, bool, int32);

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

	virtual bool TryActivateTeamSkill(int32 SlotIndex) override;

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

	UPROPERTY(VisibleAnywhere) TObjectPtr<USADamageFormula> DamageFormula;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWaveComposer> WaveComposer;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USABattleRuleEvaluator> RuleEvaluator;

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

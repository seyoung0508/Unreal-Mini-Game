#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/Core/SATypes.h"
#include "SAUnit.generated.h"

class USAHealthComponent;
class USAStatsComponent;
class USAUnitBrainComponent;
class USAHitFlashComponent;
class USAWorldHealthBarComponent;
class USADamageFormula;
class USATargetSelector;
class USAAttackBehavior;
class USAWorldTextComponent;

/** 유닛 생성 시 주입되는 모든 것 (UnitFactory 가 채움) */
struct FSAUnitSetup
{
	FSAMonsterDefinition Definition;
	int32 Level = 1;
	ESATeam Team = ESATeam::Ally;
	bool bIsBoss = false;
	float StatGrowthPerLevel = 0.08f;

	const FSAAppearanceDefinition* Appearance = nullptr;
	const FSASkillDefinition* Skill = nullptr;
	const USATargetSelector* TargetSelector = nullptr;
	const USAAttackBehavior* AttackBehavior = nullptr;

	USADamageFormula* Formula = nullptr;
	TScriptInterface<ISACombatantQuery> Combatants;
	TScriptInterface<ISAFxService> Fx;
	TScriptInterface<ISAFloatingTextService> Text;
	bool bEnableCombat = true;
};

/**
 * 몬스터 유닛 (아군/적 공용).
 * 자체 로직은 최소화하고 컴포넌트(Health/Stats/Brain/HitFlash/HealthBar)와 주입된 전략에 위임하는 "조립체".
 * 외부에는 작은 인터페이스(ISACombatant/Damageable/Healable/Modifiable)로만 노출된다.
 */
UCLASS()
class UNREAL_MINI_GAME_API ASAUnit : public ACharacter, public ISACombatant, public ISADamageable, public ISAHealable, public ISAModifiable
{
	GENERATED_BODY()

public:
	ASAUnit();

	void InitializeUnit(const FSAUnitSetup& Setup);
	void SetCombatEnabled(bool bEnabled);

	const FSAMonsterDefinition& GetDefinition() const { return Definition; }
	int32 GetLevel() const { return Level; }
	bool HasSkill() const { return bHasSkill; }
	const FSASkillDefinition& GetSkillDefinition() const { return SkillDefinition; }
	USAHealthComponent* GetHealth() const { return Health; }
	USAStatsComponent* GetStats() const { return Stats; }

	// ISACombatant
	virtual ESATeam GetTeam() const override { return Team; }
	virtual bool IsAlive() const override;
	virtual float GetHealthPercent() const override;
	// ISADamageable
	virtual FSADamageResult ReceiveDamage(const FSADamageRequest& Request) override;
	// ISAHealable
	virtual float ReceiveHeal(float Amount) override;
	virtual float GetMaxHealth() const override;
	// ISAModifiable
	virtual void AddStatModifier(const FSAStatModifier& Modifier) override;

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	void HandleHealthChanged(float Current, float Max);
	void HandleDeath(AActor* DeadActor);
	FVector GetNumberLocation() const;

	UPROPERTY(VisibleAnywhere) TObjectPtr<USAHealthComponent> Health;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAStatsComponent> Stats;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAUnitBrainComponent> Brain;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAHitFlashComponent> HitFlash;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> VisualRoot;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWorldHealthBarComponent> HealthBar;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWorldTextComponent> NameTag;

	UPROPERTY() TObjectPtr<USADamageFormula> Formula;
	UPROPERTY() TScriptInterface<ISAFxService> Fx;
	UPROPERTY() TScriptInterface<ISAFloatingTextService> Text;
	UPROPERTY() FSAMonsterDefinition Definition;
	UPROPERTY() FSASkillDefinition SkillDefinition;

	bool bHasSkill = false;
	int32 Level = 1;
	ESATeam Team = ESATeam::Ally;
	float VisualScale = 1.f;
	float CapsuleHalfHeight = 80.f;
	float DeathTime = -1.f;
};

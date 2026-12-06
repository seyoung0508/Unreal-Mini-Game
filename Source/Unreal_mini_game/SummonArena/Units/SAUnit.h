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

	virtual ESATeam GetTeam() const override { return Team; }
	virtual bool IsAlive() const override;
	virtual float GetHealthPercent() const override;
	virtual FSADamageResult ReceiveDamage(const FSADamageRequest& Request) override;
	virtual float ReceiveHeal(float Amount) override;
	virtual float GetMaxHealth() const override;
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

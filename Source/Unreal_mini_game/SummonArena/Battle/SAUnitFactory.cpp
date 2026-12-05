#include "SummonArena/Battle/SAUnitFactory.h"
#include "SummonArena/Units/SACommander.h"
#include "SummonArena/Units/SAUnit.h"
#include "SummonArena/Combat/SADamageFormula.h"
#include "SummonArena/Data/SAAppearanceCatalog.h"
#include "SummonArena/Data/SASkillCatalog.h"
#include "SummonArena/Skills/SAStrategyRegistrySubsystem.h"
#include "SummonArena/Core/SALog.h"
#include "SummonArena/Core/SASettings.h"
#include "Engine/World.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimInstance.h"

void USAUnitFactory::Initialize(const FSABattleDependencies& InDependencies, USADamageFormula* InFormula, TScriptInterface<ISACombatantQuery> InCombatants)
{
	Dependencies = InDependencies;
	Formula = InFormula;
	Combatants = InCombatants;
}

ASAUnit* USAUnitFactory::SpawnUnit(UWorld* World, const FSAMonsterDefinition& Definition, int32 Level, ESATeam Team, bool bIsBoss, const FTransform& Transform) const
{
	if (!World || !Dependencies.IsValid())
	{
		return nullptr;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	ASAUnit* Unit = World->SpawnActor<ASAUnit>(ASAUnit::StaticClass(), Transform, Params);
	if (!Unit)
	{
		return nullptr;
	}

	const USAStrategyRegistrySubsystem* Strategies = Dependencies.Strategies;
	FSAUnitSetup Setup;
	Setup.Definition = Definition;
	Setup.Level = Level;
	Setup.Team = Team;
	Setup.bIsBoss = bIsBoss;
	Setup.StatGrowthPerLevel = GetDefault<USASettings>()->StatGrowthPerLevel;
	Setup.Appearance = Dependencies.Appearances->FindAppearance(Definition.AppearanceId);
	Setup.Skill = Definition.SkillId.IsNone() ? nullptr : Dependencies.Skills->FindSkill(Definition.SkillId);
	Setup.TargetSelector = Strategies->GetTargetSelectors().Find(Definition.BasicAttack.Targeting);
	Setup.AttackBehavior = Strategies->GetAttackBehaviors().Find(Definition.BasicAttack.Type);
	Setup.Formula = Formula;
	Setup.Combatants = Combatants;
	Setup.Fx = Dependencies.Fx;
	Setup.Text = Dependencies.Text;
	Setup.bEnableCombat = true;

	if (!Setup.TargetSelector)
	{
		Setup.TargetSelector = Strategies->GetTargetSelectors().Find(TEXT("Nearest"));
		UE_LOG(LogSummonArena, Warning, TEXT("%s: unknown targeting '%s', using Nearest"), *Definition.Id.ToString(), *Definition.BasicAttack.Targeting.ToString());
	}
	if (!Setup.AttackBehavior)
	{
		Setup.AttackBehavior = Strategies->GetAttackBehaviors().Find(TEXT("Melee"));
		UE_LOG(LogSummonArena, Warning, TEXT("%s: unknown attack '%s', using Melee"), *Definition.Id.ToString(), *Definition.BasicAttack.Type.ToString());
	}

	Unit->InitializeUnit(Setup);
	return Unit;
}

ASACommander* USAUnitFactory::SpawnCommander(UWorld* World, const FTransform& Transform, TScriptInterface<ISABattleCommands> Commands) const
{
	if (!World || !Dependencies.IsValid())
	{
		return nullptr;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	ASACommander* Commander = World->SpawnActor<ASACommander>(ASACommander::StaticClass(), Transform, Params);
	if (!Commander)
	{
		return nullptr;
	}

	const USASettings* Settings = GetDefault<USASettings>();
	FSACommanderSetup Setup;
	Setup.Stats = Settings->CommanderStats;
	Setup.Element = Settings->CommanderElement;
	Setup.Appearance = Dependencies.Appearances->FindAppearance(Settings->CommanderAppearanceId);
	Setup.SkeletalMesh = Cast<USkeletalMesh>(Settings->CommanderSkeletalMesh.TryLoad());
	Setup.AnimClass = Settings->CommanderAnimClass.TryLoadClass<UAnimInstance>();
	Setup.Formula = Formula;
	Setup.Combatants = Combatants;
	Setup.Commands = Commands;
	Setup.Fx = Dependencies.Fx;
	Setup.Text = Dependencies.Text;
	Commander->InitializeCommander(Setup);
	return Commander;
}

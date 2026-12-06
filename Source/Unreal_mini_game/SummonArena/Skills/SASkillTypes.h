#pragma once

#include "CoreMinimal.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"

struct FSASkillContext
{
	AActor* Caster = nullptr;
	ESATeam CasterTeam = ESATeam::Ally;
	float CasterAttack = 0.f;
	float CritChance = 0.f;
	ESAElement Element = ESAElement::Fire;

	ISACombatantQuery* Combatants = nullptr;
	ISASkillCostPool* CostPool = nullptr;
	ISARewardSink* Rewards = nullptr;
	TScriptInterface<ISAFxService> Fx;
	FRandomStream* Rng = nullptr;
};

struct FSATargetSelection
{
	TArray<AActor*> Targets;
	FVector Center = FVector::ZeroVector;
};

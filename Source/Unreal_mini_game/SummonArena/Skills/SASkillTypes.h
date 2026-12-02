#pragma once

#include "CoreMinimal.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"

/**
 * 스킬/아이템 실행 컨텍스트.
 * 타겟팅/효과 전략은 유닛이나 전투 세션 클래스를 몰라도 되고, 필요한 인터페이스만 사용한다 (DIP, ISP).
 */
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

/** 타겟팅 결과 */
struct FSATargetSelection
{
	TArray<AActor*> Targets;
	FVector Center = FVector::ZeroVector;
};

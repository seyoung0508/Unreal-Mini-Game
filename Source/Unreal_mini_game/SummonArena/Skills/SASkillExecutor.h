#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypeRegistry.h"
#include "SummonArena/Skills/SASkillTypes.h"

class USATargetingRule;
class USASkillEffect;

/**
 * "타겟팅 1개 + 효과 N개 + 이펙트" 를 실행하는 순서만 담당 (SRP).
 * 스킬과 드롭 아이템이 같은 실행기를 공유한다 (데이터 구조만 다를 뿐 실행 규칙은 같음).
 */
class UNREAL_MINI_GAME_API FSASkillExecutor
{
public:
	FSASkillExecutor() = default;
	FSASkillExecutor(const TSATypeRegistry<USATargetingRule>* InTargetingRules, const TSATypeRegistry<USASkillEffect>* InEffects)
		: TargetingRules(InTargetingRules), Effects(InEffects)
	{
	}

	bool IsValid() const { return TargetingRules && Effects; }

	/** 하나라도 적용되면 true (대상이 없으면 false -> 호출자는 코스트를 소모하지 않는다) */
	bool Execute(const FSASkillTargeting& Targeting, const TArray<FSASkillEffectSpec>& EffectSpecs, FName FxPreset,
		const FLinearColor& FxColor, const FSASkillContext& Context) const;

	static ESAFxPreset ParseFxPreset(FName PresetName);

private:
	const TSATypeRegistry<USATargetingRule>* TargetingRules = nullptr;
	const TSATypeRegistry<USASkillEffect>* Effects = nullptr;
};

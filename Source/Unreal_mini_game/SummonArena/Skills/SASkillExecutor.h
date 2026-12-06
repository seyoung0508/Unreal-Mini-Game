#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypeRegistry.h"
#include "SummonArena/Skills/SASkillTypes.h"

class USATargetingRule;
class USASkillEffect;

class UNREAL_MINI_GAME_API FSASkillExecutor
{
public:
	FSASkillExecutor() = default;
	FSASkillExecutor(const TSATypeRegistry<USATargetingRule>* InTargetingRules, const TSATypeRegistry<USASkillEffect>* InEffects)
		: TargetingRules(InTargetingRules), Effects(InEffects)
	{
	}

	bool IsValid() const { return TargetingRules && Effects; }

	bool Execute(const FSASkillTargeting& Targeting, const TArray<FSASkillEffectSpec>& EffectSpecs, FName FxPreset,
		const FLinearColor& FxColor, const FSASkillContext& Context) const;

	static ESAFxPreset ParseFxPreset(FName PresetName);

private:
	const TSATypeRegistry<USATargetingRule>* TargetingRules = nullptr;
	const TSATypeRegistry<USASkillEffect>* Effects = nullptr;
};

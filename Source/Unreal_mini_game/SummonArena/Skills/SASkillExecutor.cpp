#include "SummonArena/Skills/SASkillExecutor.h"
#include "SummonArena/Skills/SASkillEffects.h"
#include "SummonArena/Skills/SATargetingRules.h"
#include "SummonArena/Core/SALog.h"

ESAFxPreset FSASkillExecutor::ParseFxPreset(FName PresetName)
{
	if (PresetName.IsNone())
	{
		return ESAFxPreset::None;
	}
	const int64 Value = StaticEnum<ESAFxPreset>()->GetValueByNameString(PresetName.ToString());
	return Value == INDEX_NONE ? ESAFxPreset::Burst : static_cast<ESAFxPreset>(Value);
}

bool FSASkillExecutor::Execute(const FSASkillTargeting& Targeting, const TArray<FSASkillEffectSpec>& EffectSpecs, FName FxPreset,
	const FLinearColor& FxColor, const FSASkillContext& Context) const
{
	if (!IsValid())
	{
		return false;
	}
	const USATargetingRule* Rule = TargetingRules->Find(Targeting.Type);
	if (!Rule)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("Unknown targeting type '%s'"), *Targeting.Type.ToString());
		return false;
	}

	const FSATargetSelection Selection = Rule->Select(Context, Targeting);
	if (Selection.Targets.Num() == 0)
	{
		return false;
	}

	bool bAnyApplied = false;
	for (const FSASkillEffectSpec& Spec : EffectSpecs)
	{
		if (const USASkillEffect* Effect = Effects->Find(Spec.Type))
		{
			bAnyApplied |= Effect->Apply(Context, Spec, Selection);
		}
		else
		{
			UE_LOG(LogSummonArena, Warning, TEXT("Unknown effect type '%s'"), *Spec.Type.ToString());
		}
	}

	const ESAFxPreset Preset = ParseFxPreset(FxPreset);
	if (bAnyApplied && Preset != ESAFxPreset::None)
	{
		if (ISAFxService* Fx = Context.Fx.GetInterface())
		{
			FSAFxRequest Request;
			Request.Preset = Preset;
			Request.Location = Selection.Center;
			Request.Color = FxColor;
			Request.Scale = Preset == ESAFxPreset::Shockwave ? Targeting.GetParam(TEXT("Radius"), 300.f) / 100.f : 1.5f;
			Fx->PlayFx(Request);
		}
	}
	return bAnyApplied;
}

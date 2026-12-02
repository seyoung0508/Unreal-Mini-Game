#include "SummonArena/Core/SATypes.h"

FSAStatBlock FSAStatBlock::ScaledForLevel(int32 Level, float GrowthPerLevel) const
{
	const float Factor = 1.f + FMath::Max(0.f, GrowthPerLevel) * static_cast<float>(FMath::Max(0, Level - 1));
	FSAStatBlock Out = *this;
	Out.MaxHealth *= Factor;
	Out.Attack *= Factor;
	Out.Defense *= Factor;
	return Out;
}

float FSASkillTargeting::GetParam(FName Key, float DefaultValue) const
{
	const float* Found = Params.Find(Key);
	return Found ? *Found : DefaultValue;
}

float FSASkillEffectSpec::GetParam(FName Key, float DefaultValue) const
{
	const float* Found = Params.Find(Key);
	return Found ? *Found : DefaultValue;
}

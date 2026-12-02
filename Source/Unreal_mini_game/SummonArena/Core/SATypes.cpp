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

namespace SAStyle
{
	FLinearColor ElementColor(ESAElement Element)
	{
		switch (Element)
		{
		case ESAElement::Fire:   return FLinearColor(1.00f, 0.28f, 0.10f);
		case ESAElement::Water:  return FLinearColor(0.10f, 0.45f, 1.00f);
		case ESAElement::Nature: return FLinearColor(0.20f, 0.85f, 0.25f);
		case ESAElement::Light:  return FLinearColor(1.00f, 0.90f, 0.45f);
		case ESAElement::Dark:   return FLinearColor(0.50f, 0.18f, 0.80f);
		default:                 return FLinearColor::White;
		}
	}

	FLinearColor RarityColor(ESARarity Rarity)
	{
		switch (Rarity)
		{
		case ESARarity::SSR: return FLinearColor(0.90f, 0.35f, 1.00f);
		case ESARarity::SR:  return FLinearColor(1.00f, 0.78f, 0.15f);
		case ESARarity::R:
		default:             return FLinearColor(0.45f, 0.70f, 1.00f);
		}
	}

	FString RarityLabel(ESARarity Rarity)
	{
		return StaticEnum<ESARarity>()->GetNameStringByValue(static_cast<int64>(Rarity));
	}

	FString ElementLabel(ESAElement Element)
	{
		return StaticEnum<ESAElement>()->GetNameStringByValue(static_cast<int64>(Element));
	}
}

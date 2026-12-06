#include "SummonArena/Combat/SADamageFormula.h"
#include "HAL/PlatformTime.h"

float SAElementChart::GetMultiplier(ESAElement Attacker, ESAElement Defender)
{
	auto Beats = [](ESAElement A, ESAElement B)
	{
		return (A == ESAElement::Fire && B == ESAElement::Nature)
			|| (A == ESAElement::Nature && B == ESAElement::Water)
			|| (A == ESAElement::Water && B == ESAElement::Fire);
	};
	if (Beats(Attacker, Defender))
	{
		return Advantage;
	}
	if (Beats(Defender, Attacker))
	{
		return Disadvantage;
	}
	const bool bLightDark = (Attacker == ESAElement::Light && Defender == ESAElement::Dark)
		|| (Attacker == ESAElement::Dark && Defender == ESAElement::Light);
	return bLightDark ? Advantage : 1.f;
}

USAElementalDamageFormula::USAElementalDamageFormula()
{
	Stream.Initialize(static_cast<int32>(FPlatformTime::Cycles()));
}

// 상성, 방어력, 난수, 치명타를 곱해서 최종 피해를 계산했습니다.
FSADamageResult USAElementalDamageFormula::Calculate(const FSADamageRequest& Request, const FSADefenseInfo& Defense) const
{
	FSADamageResult Result;
	Result.ElementMultiplier = SAElementChart::GetMultiplier(Request.Element, Defense.Element);

	const float Mitigation = 100.f / (100.f + FMath::Max(0.f, Defense.Defense));
	float Amount = FMath::Max(0.f, Request.BaseDamage) * Result.ElementMultiplier * Mitigation;
	if (bUseVariance)
	{
		Amount *= Stream.FRandRange(0.95f, 1.05f);
	}

	Result.bCritical = Request.CritChance > 0.f && Stream.FRand() < Request.CritChance;
	if (Result.bCritical)
	{
		Amount *= CriticalMultiplier;
	}
	Result.Amount = FMath::Max(1.f, FMath::RoundToFloat(Amount));
	Result.bApplied = true;
	return Result;
}

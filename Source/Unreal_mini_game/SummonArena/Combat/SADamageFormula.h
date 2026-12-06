#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Combat/SACombatTypes.h"
#include "SADamageFormula.generated.h"

namespace SAElementChart
{
	constexpr float Advantage = 1.5f;
	constexpr float Disadvantage = 0.75f;

	UNREAL_MINI_GAME_API float GetMultiplier(ESAElement Attacker, ESAElement Defender);
}

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USADamageFormula : public UObject
{
	GENERATED_BODY()

public:
	virtual FSADamageResult Calculate(const FSADamageRequest& Request, const FSADefenseInfo& Defense) const
		PURE_VIRTUAL(USADamageFormula::Calculate, return FSADamageResult(););
};

UCLASS()
class UNREAL_MINI_GAME_API USAElementalDamageFormula : public USADamageFormula
{
	GENERATED_BODY()

public:
	USAElementalDamageFormula();

	static constexpr float CriticalMultiplier = 1.5f;

	virtual FSADamageResult Calculate(const FSADamageRequest& Request, const FSADefenseInfo& Defense) const override;

	void SetSeed(int32 Seed) { Stream.Initialize(Seed); }
	void SetVarianceEnabled(bool bEnabled) { bUseVariance = bEnabled; }

private:
	mutable FRandomStream Stream;
	bool bUseVariance = true;
};

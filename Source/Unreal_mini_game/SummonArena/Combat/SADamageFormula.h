#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Combat/SACombatTypes.h"
#include "SADamageFormula.generated.h"

/** 속성 상성표: Fire > Nature > Water > Fire (1.5 / 0.75), Light <-> Dark (서로 1.5) */
namespace SAElementChart
{
	constexpr float Advantage = 1.5f;
	constexpr float Disadvantage = 0.75f;

	UNREAL_MINI_GAME_API float GetMultiplier(ESAElement Attacker, ESAElement Defender);
}

/**
 * 데미지 공식 추상화. 유닛은 "어떤 공식인지" 모르고 이 추상에만 의존한다 (DIP).
 * 계약(LSP): 입력을 변경하지 않고, bApplied=true 결과의 Amount 는 1 이상.
 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USADamageFormula : public UObject
{
	GENERATED_BODY()

public:
	virtual FSADamageResult Calculate(const FSADamageRequest& Request, const FSADefenseInfo& Defense) const
		PURE_VIRTUAL(USADamageFormula::Calculate, return FSADamageResult(););
};

/**
 * 기본 공식
 *   Damage = Base x 상성 x 100/(100+DEF) x 난수(0.95~1.05) x (치명타 1.5), 최소 1
 */
UCLASS()
class UNREAL_MINI_GAME_API USAElementalDamageFormula : public USADamageFormula
{
	GENERATED_BODY()

public:
	USAElementalDamageFormula();

	static constexpr float CriticalMultiplier = 1.5f;

	virtual FSADamageResult Calculate(const FSADamageRequest& Request, const FSADefenseInfo& Defense) const override;

	/** 테스트용: 난수 고정 / 편차 제거 */
	void SetSeed(int32 Seed) { Stream.Initialize(Seed); }
	void SetVarianceEnabled(bool bEnabled) { bUseVariance = bEnabled; }

private:
	mutable FRandomStream Stream;
	bool bUseVariance = true;
};

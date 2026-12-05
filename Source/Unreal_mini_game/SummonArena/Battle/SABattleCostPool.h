#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SABattleCostPool.generated.h"

/** EX 코스트 (블루 아카이브 방식): 시간에 따라 회복, 스킬 사용 시 소모 */
UCLASS()
class UNREAL_MINI_GAME_API USABattleCostPool : public UObject, public ISASkillCostPool
{
	GENERATED_BODY()

public:
	void Configure(float InMaxCost, float InRegenPerSecond, float InStartingCost);
	void Tick(float DeltaSeconds);

	virtual float GetCurrentCost() const override { return Current; }
	virtual float GetMaxCost() const override { return MaxCost; }
	virtual bool TrySpendCost(float Amount) override;
	virtual void AddCost(float Amount) override;

private:
	float Current = 0.f;
	float MaxCost = 10.f;
	float RegenPerSecond = 0.5f;
};

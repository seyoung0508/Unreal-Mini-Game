#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SABattleCostPool.generated.h"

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

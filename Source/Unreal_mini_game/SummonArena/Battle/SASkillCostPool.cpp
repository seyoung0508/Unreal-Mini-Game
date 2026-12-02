#include "SummonArena/Battle/SASkillCostPool.h"

void USASkillCostPool::Configure(float InMaxCost, float InRegenPerSecond, float InStartingCost)
{
	MaxCost = FMath::Max(1.f, InMaxCost);
	RegenPerSecond = FMath::Max(0.f, InRegenPerSecond);
	Current = FMath::Clamp(InStartingCost, 0.f, MaxCost);
}

void USASkillCostPool::Tick(float DeltaSeconds)
{
	AddCost(RegenPerSecond * DeltaSeconds);
}

bool USASkillCostPool::TrySpendCost(float Amount)
{
	if (Amount < 0.f || Current + KINDA_SMALL_NUMBER < Amount)
	{
		return false;
	}
	Current = FMath::Max(0.f, Current - Amount);
	return true;
}

void USASkillCostPool::AddCost(float Amount)
{
	if (Amount > 0.f)
	{
		Current = FMath::Min(MaxCost, Current + Amount);
	}
}

#include "SummonArena/Combat/SAStatsComponent.h"

USAStatsComponent::USAStatsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f;
}

void USAStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	bool bChanged = false;
	for (int32 Index = ActiveModifiers.Num() - 1; Index >= 0; --Index)
	{
		ActiveModifiers[Index].RemainingTime -= DeltaTime;
		if (ActiveModifiers[Index].RemainingTime <= 0.f)
		{
			ActiveModifiers.RemoveAtSwap(Index);
			bChanged = true;
		}
	}
	if (bChanged)
	{
		OnModifiersChanged.Broadcast();
	}
}

void USAStatsComponent::SetBaseStats(const FSAStatBlock& InStats, ESAElement InElement)
{
	BaseStats = InStats;
	Element = InElement;
	ClearModifiers();
}

void USAStatsComponent::AddModifier(const FSAStatModifier& Modifier)
{
	if (Modifier.Duration <= 0.f)
	{
		return;
	}
	FActiveModifier Active;
	Active.Modifier = Modifier;
	Active.RemainingTime = Modifier.Duration;
	ActiveModifiers.Add(Active);
	OnModifiersChanged.Broadcast();
}

void USAStatsComponent::ClearModifiers()
{
	ActiveModifiers.Reset();
	OnModifiersChanged.Broadcast();
}

float USAStatsComponent::GetAttack() const
{
	float Multiplier = 1.f;
	for (const FActiveModifier& Active : ActiveModifiers)
	{
		Multiplier *= Active.Modifier.AttackMultiplier;
	}
	return BaseStats.Attack * Multiplier;
}

float USAStatsComponent::GetDefense() const
{
	float Multiplier = 1.f;
	for (const FActiveModifier& Active : ActiveModifiers)
	{
		Multiplier *= Active.Modifier.DefenseMultiplier;
	}
	return BaseStats.Defense * Multiplier;
}

bool USAStatsComponent::HasActiveBuff() const
{
	return ActiveModifiers.ContainsByPredicate([](const FActiveModifier& Active) { return Active.Modifier.AttackMultiplier > 1.f; });
}

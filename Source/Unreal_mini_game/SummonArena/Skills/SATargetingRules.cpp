#include "SummonArena/Skills/SATargetingRules.h"
#include "GameFramework/Actor.h"

FSATargetSelection USATargeting_NearestEnemyArea::Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const
{
	FSATargetSelection Selection;
	if (!Context.Caster || !Context.Combatants)
	{
		return Selection;
	}
	TArray<AActor*> Enemies;
	Context.Combatants->GetLivingCombatants(SATeamUtil::Opposite(Context.CasterTeam), Enemies);

	AActor* Nearest = nullptr;
	float BestDistSq = TNumericLimits<float>::Max();
	for (AActor* Enemy : Enemies)
	{
		const float DistSq = FVector::DistSquared2D(Context.Caster->GetActorLocation(), Enemy->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Nearest = Enemy;
		}
	}
	if (!Nearest)
	{
		return Selection;
	}

	Selection.Center = Nearest->GetActorLocation();
	const float RadiusSq = FMath::Square(FMath::Max(0.f, Spec.GetParam(TEXT("Radius"), 400.f)));
	for (AActor* Enemy : Enemies)
	{
		if (FVector::DistSquared2D(Enemy->GetActorLocation(), Selection.Center) <= RadiusSq)
		{
			Selection.Targets.Add(Enemy);
		}
	}
	return Selection;
}

FSATargetSelection USATargeting_AllAllies::Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const
{
	FSATargetSelection Selection;
	if (Context.Combatants)
	{
		Context.Combatants->GetLivingCombatants(Context.CasterTeam, Selection.Targets);
	}
	Selection.Center = Context.Caster ? Context.Caster->GetActorLocation() : FVector::ZeroVector;
	return Selection;
}

FSATargetSelection USATargeting_RandomEnemies::Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const
{
	FSATargetSelection Selection;
	if (!Context.Combatants)
	{
		return Selection;
	}
	TArray<AActor*> Enemies;
	Context.Combatants->GetLivingCombatants(SATeamUtil::Opposite(Context.CasterTeam), Enemies);
	if (Enemies.Num() == 0)
	{
		return Selection;
	}

	const int32 Count = FMath::Max(1, FMath::RoundToInt(Spec.GetParam(TEXT("Count"), 1.f)));
	for (int32 Index = 0; Index < Count; ++Index)
	{
		const int32 Pick = Context.Rng ? Context.Rng->RandRange(0, Enemies.Num() - 1) : FMath::RandRange(0, Enemies.Num() - 1);
		Selection.Targets.Add(Enemies[Pick]);
	}
	Selection.Center = Context.Caster ? Context.Caster->GetActorLocation() : Selection.Targets[0]->GetActorLocation();
	return Selection;
}

FSATargetSelection USATargeting_Self::Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const
{
	FSATargetSelection Selection;
	if (Context.Caster)
	{
		Selection.Targets.Add(Context.Caster);
		Selection.Center = Context.Caster->GetActorLocation();
	}
	return Selection;
}

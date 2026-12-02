#include "SummonArena/Combat/SABasicAttackStrategies.h"
#include "SummonArena/Combat/SAProjectile.h"
#include "GameFramework/Actor.h"

AActor* USATargetSelector_Nearest::SelectTarget(const AActor* Self, const TArray<AActor*>& Candidates) const
{
	if (!Self)
	{
		return nullptr;
	}
	AActor* Best = nullptr;
	float BestDistSq = TNumericLimits<float>::Max();
	for (AActor* Candidate : Candidates)
	{
		if (!IsValid(Candidate))
		{
			continue;
		}
		const float DistSq = FVector::DistSquared2D(Self->GetActorLocation(), Candidate->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Candidate;
		}
	}
	return Best;
}

AActor* USATargetSelector_LowestHealth::SelectTarget(const AActor* Self, const TArray<AActor*>& Candidates) const
{
	AActor* Best = nullptr;
	float BestPercent = TNumericLimits<float>::Max();
	for (AActor* Candidate : Candidates)
	{
		const ISACombatant* Combatant = Cast<ISACombatant>(Candidate);
		if (!IsValid(Candidate) || !Combatant)
		{
			continue;
		}
		const float Percent = Combatant->GetHealthPercent();
		if (Percent < BestPercent)
		{
			BestPercent = Percent;
			Best = Candidate;
		}
	}
	return Best;
}

void USAAttackBehavior_Melee::Execute(const FSAAttackContext& Context) const
{
	ISADamageable* Damageable = Cast<ISADamageable>(Context.Target);
	if (!Context.Attacker || !Damageable)
	{
		return;
	}
	Damageable->ReceiveDamage(Context.Damage);

	if (ISAFxService* Fx = Context.Fx.GetInterface())
	{
		FSAFxRequest Request;
		Request.Preset = ESAFxPreset::HitSpark;
		Request.Location = FMath::Lerp(Context.Attacker->GetActorLocation(), Context.Target->GetActorLocation(), 0.75f);
		Request.Color = SAStyle::ElementColor(Context.Damage.Element);
		Fx->PlayFx(Request);
	}
}

void USAAttackBehavior_Ranged::Execute(const FSAAttackContext& Context) const
{
	if (!Context.Attacker || !Context.Target)
	{
		return;
	}
	ASAProjectile::FLaunchParams Params;
	Params.From = Context.Attacker->GetActorLocation() + Context.Attacker->GetActorForwardVector() * 60.f + FVector(0.f, 0.f, 40.f);
	Params.Direction = (Context.Target->GetActorLocation() - Params.From).GetSafeNormal();
	Params.HomingTarget = Context.Target;
	Params.Damage = Context.Damage;
	Params.OwnerTeam = Context.AttackerTeam;
	Params.Speed = 1500.f;
	Params.Fx = Context.Fx;
	ASAProjectile::Launch(Context.Attacker->GetWorld(), Params);
}

#include "SummonArena/Skills/SASkillEffects.h"
#include "SummonArena/Combat/SAProjectile.h"
#include "GameFramework/Actor.h"

FSADamageRequest USASkillEffect::MakeDamage(const FSASkillContext& Context, float AttackRatio)
{
	FSADamageRequest Request;
	Request.Instigator = Context.Caster;
	Request.BaseDamage = Context.CasterAttack * FMath::Max(0.f, AttackRatio);
	Request.Element = Context.Element;
	Request.CritChance = Context.CritChance;
	Request.bIsSkill = true;
	return Request;
}

void USASkillEffect::PlayFxOn(const FSASkillContext& Context, ESAFxPreset Preset, const FVector& Location, const FLinearColor& Color, float Scale)
{
	if (ISAFxService* Fx = Context.Fx.GetInterface())
	{
		FSAFxRequest Request;
		Request.Preset = Preset;
		Request.Location = Location;
		Request.Color = Color;
		Request.Scale = Scale;
		Fx->PlayFx(Request);
	}
}

bool USASkillEffect_Damage::Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const
{
	const FSADamageRequest Request = MakeDamage(Context, Spec.GetParam(TEXT("AttackRatio"), 1.f));
	bool bApplied = false;
	for (AActor* Target : Selection.Targets)
	{
		if (ISADamageable* Damageable = Cast<ISADamageable>(Target))
		{
			bApplied |= Damageable->ReceiveDamage(Request).bApplied;
			PlayFxOn(Context, ESAFxPreset::HitSpark, Target->GetActorLocation(), SAStyle::ElementColor(Context.Element), 1.3f);
		}
	}
	return bApplied;
}

bool USASkillEffect_Heal::Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const
{
	const float FromAttack = Context.CasterAttack * Spec.GetParam(TEXT("AttackRatio"), 0.f);
	const float MaxHealthRatio = Spec.GetParam(TEXT("MaxHealthRatio"), 0.f);
	bool bApplied = false;
	for (AActor* Target : Selection.Targets)
	{
		if (ISAHealable* Healable = Cast<ISAHealable>(Target))
		{
			const float Amount = FromAttack + Healable->GetMaxHealth() * MaxHealthRatio;
			bApplied |= Healable->ReceiveHeal(Amount) > 0.f;
			PlayFxOn(Context, ESAFxPreset::Heal, Target->GetActorLocation(), FLinearColor(0.25f, 1.f, 0.4f));
		}
	}
	return bApplied;
}

bool USASkillEffect_StatModifier::Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const
{
	FSAStatModifier Modifier;
	Modifier.AttackMultiplier = Spec.GetParam(TEXT("AttackMul"), 1.f);
	Modifier.DefenseMultiplier = Spec.GetParam(TEXT("DefenseMul"), 1.f);
	Modifier.Duration = Spec.GetParam(TEXT("Duration"), 5.f);

	const bool bDebuff = Modifier.AttackMultiplier < 1.f || Modifier.DefenseMultiplier < 1.f;
	bool bApplied = false;
	for (AActor* Target : Selection.Targets)
	{
		if (ISAModifiable* Modifiable = Cast<ISAModifiable>(Target))
		{
			Modifiable->AddStatModifier(Modifier);
			bApplied = true;
			PlayFxOn(Context, ESAFxPreset::Buff, Target->GetActorLocation(), bDebuff ? FLinearColor(0.5f, 0.2f, 0.8f) : FLinearColor(1.f, 0.75f, 0.1f));
		}
	}
	return bApplied;
}

bool USASkillEffect_Projectile::Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const
{
	if (!Context.Caster || Selection.Targets.Num() == 0)
	{
		return false;
	}
	UWorld* World = Context.Caster->GetWorld();
	const FVector Origin = Context.Caster->GetActorLocation() + FVector(0.f, 0.f, 120.f);
	for (AActor* Target : Selection.Targets)
	{
		const FVector Spread(FMath::FRandRange(-60.f, 60.f), FMath::FRandRange(-120.f, 120.f), FMath::FRandRange(0.f, 80.f));
		ASAProjectile::FLaunchParams Params;
		Params.From = Origin + Spread;
		Params.Direction = (FVector::UpVector * 0.6f + (Target->GetActorLocation() - Params.From).GetSafeNormal()).GetSafeNormal();
		Params.HomingTarget = Target;
		Params.Damage = MakeDamage(Context, Spec.GetParam(TEXT("AttackRatio"), 1.f));
		Params.OwnerTeam = Context.CasterTeam;
		Params.Speed = Spec.GetParam(TEXT("Speed"), 1600.f);
		Params.Size = 1.3f;
		Params.Fx = Context.Fx;
		ASAProjectile::Launch(World, Params);
	}
	return true;
}

bool USASkillEffect_AddCost::Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const
{
	const float Amount = Spec.GetParam(TEXT("Amount"), 0.f);
	if (!Context.CostPool || Amount <= 0.f)
	{
		return false;
	}
	Context.CostPool->AddCost(Amount);
	return true;
}

bool USASkillEffect_AddGems::Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const
{
	const int32 Amount = FMath::RoundToInt(Spec.GetParam(TEXT("Amount"), 0.f));
	if (!Context.Rewards || Amount <= 0)
	{
		return false;
	}
	Context.Rewards->AddBonusGems(Amount);
	return true;
}

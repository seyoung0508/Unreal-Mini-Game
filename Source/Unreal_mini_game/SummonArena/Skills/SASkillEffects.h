#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Skills/SASkillTypes.h"
#include "SASkillEffects.generated.h"

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USASkillEffect : public UObject
{
	GENERATED_BODY()

public:
	virtual FName GetTypeKey() const PURE_VIRTUAL(USASkillEffect::GetTypeKey, return NAME_None;);
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const
		PURE_VIRTUAL(USASkillEffect::Apply, return false;);

protected:
	static FSADamageRequest MakeDamage(const FSASkillContext& Context, float AttackRatio);
	static void PlayFxOn(const FSASkillContext& Context, ESAFxPreset Preset, const FVector& Location, const FLinearColor& Color, float Scale = 1.f);
};

UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_Damage : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Damage"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_Heal : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Heal"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_StatModifier : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("StatModifier"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_Projectile : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Projectile"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_AddCost : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("AddCost"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_AddGems : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("AddGems"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

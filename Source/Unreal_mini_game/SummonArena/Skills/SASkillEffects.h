#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Skills/SASkillTypes.h"
#include "SASkillEffects.generated.h"

/**
 * 스킬/아이템 효과 1개. JSON Effects[].Type 키로 선택된다.
 * 스킬 = 타겟팅 1개 + 효과 N개 조합이므로, 새 스킬 대부분은 코드 없이 JSON 조합만으로 만든다.
 * 계약(LSP): 적용된 것이 하나도 없으면 false 를 반환하고, 상태를 남기지 않는다.
 */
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

/** 피해: Params.AttackRatio */
UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_Damage : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Damage"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

/** 회복: Params.AttackRatio (시전자 공격력 비례) + Params.MaxHealthRatio (대상 최대 HP 비례) */
UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_Heal : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Heal"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

/** 능력치 배율: Params.AttackMul, Params.DefenseMul, Params.Duration */
UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_StatModifier : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("StatModifier"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

/** 대상마다 유도탄 1발: Params.AttackRatio, Params.Speed */
UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_Projectile : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Projectile"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

/** EX 코스트 획득: Params.Amount */
UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_AddCost : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("AddCost"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

/** 전투 보너스 젬: Params.Amount */
UCLASS()
class UNREAL_MINI_GAME_API USASkillEffect_AddGems : public USASkillEffect
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("AddGems"); }
	virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};

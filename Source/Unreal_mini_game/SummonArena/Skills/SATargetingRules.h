#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Skills/SASkillTypes.h"
#include "SATargetingRules.generated.h"

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USATargetingRule : public UObject
{
	GENERATED_BODY()

public:
	virtual FName GetTypeKey() const PURE_VIRTUAL(USATargetingRule::GetTypeKey, return NAME_None;);
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const
		PURE_VIRTUAL(USATargetingRule::Select, return FSATargetSelection(););
};

UCLASS()
class UNREAL_MINI_GAME_API USATargeting_NearestEnemyArea : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("NearestEnemyArea"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USATargeting_AllAllies : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("AllAllies"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USATargeting_RandomEnemies : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("RandomEnemies"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USATargeting_Self : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Self"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

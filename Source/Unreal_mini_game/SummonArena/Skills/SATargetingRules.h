#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Skills/SASkillTypes.h"
#include "SATargetingRules.generated.h"

/**
 * 스킬/아이템 대상 선정 규칙. JSON Targeting.Type 키로 선택된다.
 * 새 규칙 = 파생 클래스 1개 (레지스트리가 자동 등록, OCP).
 * 계약(LSP): 살아 있는 대상만 반환하며, 대상이 없으면 Targets 가 비어 있다.
 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USATargetingRule : public UObject
{
	GENERATED_BODY()

public:
	virtual FName GetTypeKey() const PURE_VIRTUAL(USATargetingRule::GetTypeKey, return NAME_None;);
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const
		PURE_VIRTUAL(USATargetingRule::Select, return FSATargetSelection(););
};

/** 가장 가까운 적 중심 반경(Radius) 안의 적 전부 */
UCLASS()
class UNREAL_MINI_GAME_API USATargeting_NearestEnemyArea : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("NearestEnemyArea"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

/** 시전자 팀 전체 (지휘관 포함) */
UCLASS()
class UNREAL_MINI_GAME_API USATargeting_AllAllies : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("AllAllies"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

/** 무작위 적 Count 회 (중복 허용) */
UCLASS()
class UNREAL_MINI_GAME_API USATargeting_RandomEnemies : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("RandomEnemies"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

/** 시전자 자신 */
UCLASS()
class UNREAL_MINI_GAME_API USATargeting_Self : public USATargetingRule
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Self"); }
	virtual FSATargetSelection Select(const FSASkillContext& Context, const FSASkillTargeting& Spec) const override;
};

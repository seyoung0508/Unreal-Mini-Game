#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Combat/SACombatTypes.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SABasicAttackStrategies.generated.h"

/*
 * 기본 공격 전략 (Strategy 패턴). JSON 의 BasicAttack.Type / BasicAttack.Targeting 키로 선택.
 * 모두 상태가 없는 const 객체 -> 레지스트리가 CDO 를 공유한다.
 */

/** 누구를 공격할지 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USATargetSelector : public UObject
{
	GENERATED_BODY()

public:
	virtual FName GetTypeKey() const PURE_VIRTUAL(USATargetSelector::GetTypeKey, return NAME_None;);
	/** 계약: 후보 중 하나 또는 nullptr (후보 밖의 액터를 반환하지 않음) */
	virtual AActor* SelectTarget(const AActor* Self, const TArray<AActor*>& Candidates) const
		PURE_VIRTUAL(USATargetSelector::SelectTarget, return nullptr;);
};

UCLASS()
class UNREAL_MINI_GAME_API USATargetSelector_Nearest : public USATargetSelector
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Nearest"); }
	virtual AActor* SelectTarget(const AActor* Self, const TArray<AActor*>& Candidates) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USATargetSelector_LowestHealth : public USATargetSelector
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("LowestHealth"); }
	virtual AActor* SelectTarget(const AActor* Self, const TArray<AActor*>& Candidates) const override;
};

/** 공격 실행에 필요한 값 묶음 */
struct FSAAttackContext
{
	AActor* Attacker = nullptr;
	AActor* Target = nullptr;
	FSADamageRequest Damage;
	ESATeam AttackerTeam = ESATeam::Ally;
	TScriptInterface<ISAFxService> Fx;
};

/** 어떻게 공격할지 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAAttackBehavior : public UObject
{
	GENERATED_BODY()

public:
	virtual FName GetTypeKey() const PURE_VIRTUAL(USAAttackBehavior::GetTypeKey, return NAME_None;);
	virtual void Execute(const FSAAttackContext& Context) const PURE_VIRTUAL(USAAttackBehavior::Execute, );
};

/** 근접: 즉시 피해 */
UCLASS()
class UNREAL_MINI_GAME_API USAAttackBehavior_Melee : public USAAttackBehavior
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Melee"); }
	virtual void Execute(const FSAAttackContext& Context) const override;
};

/** 원거리: 유도 투사체 */
UCLASS()
class UNREAL_MINI_GAME_API USAAttackBehavior_Ranged : public USAAttackBehavior
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Ranged"); }
	virtual void Execute(const FSAAttackContext& Context) const override;
};

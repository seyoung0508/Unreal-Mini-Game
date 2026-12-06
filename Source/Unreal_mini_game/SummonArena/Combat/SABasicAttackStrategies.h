#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Combat/SACombatTypes.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SABasicAttackStrategies.generated.h"

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USATargetSelector : public UObject
{
	GENERATED_BODY()

public:
	virtual FName GetTypeKey() const PURE_VIRTUAL(USATargetSelector::GetTypeKey, return NAME_None;);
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

struct FSAAttackContext
{
	AActor* Attacker = nullptr;
	AActor* Target = nullptr;
	FSADamageRequest Damage;
	ESATeam AttackerTeam = ESATeam::Ally;
	TScriptInterface<ISAFxService> Fx;
};

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAAttackBehavior : public UObject
{
	GENERATED_BODY()

public:
	virtual FName GetTypeKey() const PURE_VIRTUAL(USAAttackBehavior::GetTypeKey, return NAME_None;);
	virtual void Execute(const FSAAttackContext& Context) const PURE_VIRTUAL(USAAttackBehavior::Execute, );
};

UCLASS()
class UNREAL_MINI_GAME_API USAAttackBehavior_Melee : public USAAttackBehavior
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Melee"); }
	virtual void Execute(const FSAAttackContext& Context) const override;
};

UCLASS()
class UNREAL_MINI_GAME_API USAAttackBehavior_Ranged : public USAAttackBehavior
{
	GENERATED_BODY()
public:
	virtual FName GetTypeKey() const override { return TEXT("Ranged"); }
	virtual void Execute(const FSAAttackContext& Context) const override;
};

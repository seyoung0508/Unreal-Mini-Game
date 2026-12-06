#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SAUnitBrainComponent.generated.h"

class USATargetSelector;
class USAAttackBehavior;
class USAStatsComponent;

UENUM()
enum class ESABrainState : uint8
{
	Idle,
	Chasing,
	Attacking
};

UCLASS(ClassGroup = (SummonArena))
class UNREAL_MINI_GAME_API USAUnitBrainComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USAUnitBrainComponent();

	struct FSetup
	{
		TScriptInterface<ISACombatantQuery> Combatants;
		TScriptInterface<ISAFxService> Fx;
		const USATargetSelector* TargetSelector = nullptr;
		const USAAttackBehavior* AttackBehavior = nullptr;
		ESATeam Team = ESATeam::Ally;
	};

	void Setup(const FSetup& InSetup);
	void SetBrainEnabled(bool bEnabled);

	ESABrainState GetState() const { return State; }
	AActor* GetCurrentTarget() const { return CurrentTarget.Get(); }

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	bool IsTargetValid(const AActor* Target) const;
	void Retarget();

	UPROPERTY() TScriptInterface<ISACombatantQuery> Combatants;
	UPROPERTY() TScriptInterface<ISAFxService> Fx;
	UPROPERTY() TObjectPtr<USAStatsComponent> Stats;

	const USATargetSelector* TargetSelector = nullptr;
	const USAAttackBehavior* AttackBehavior = nullptr;

	TWeakObjectPtr<AActor> CurrentTarget;
	ESATeam Team = ESATeam::Ally;
	ESABrainState State = ESABrainState::Idle;
	float AttackCooldown = 0.f;
	float RetargetTimer = 0.f;
};

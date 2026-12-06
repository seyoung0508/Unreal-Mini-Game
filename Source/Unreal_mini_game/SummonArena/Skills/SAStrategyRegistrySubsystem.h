#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SummonArena/Core/SATypeRegistry.h"
#include "SummonArena/Combat/SABasicAttackStrategies.h"
#include "SummonArena/Skills/SASkillEffects.h"
#include "SummonArena/Skills/SATargetingRules.h"
#include "SAStrategyRegistrySubsystem.generated.h"

UCLASS()
class UNREAL_MINI_GAME_API USAStrategyRegistrySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	const TSATypeRegistry<USATargetingRule>& GetTargetingRules() const { return TargetingRules; }
	const TSATypeRegistry<USASkillEffect>& GetSkillEffects() const { return SkillEffects; }
	const TSATypeRegistry<USAAttackBehavior>& GetAttackBehaviors() const { return AttackBehaviors; }
	const TSATypeRegistry<USATargetSelector>& GetTargetSelectors() const { return TargetSelectors; }

private:
	TSATypeRegistry<USATargetingRule> TargetingRules;
	TSATypeRegistry<USASkillEffect> SkillEffects;
	TSATypeRegistry<USAAttackBehavior> AttackBehaviors;
	TSATypeRegistry<USATargetSelector> TargetSelectors;
};

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SummonArena/Core/SATypeRegistry.h"
#include "SummonArena/Combat/SABasicAttackStrategies.h"
#include "SummonArena/Skills/SASkillEffects.h"
#include "SummonArena/Skills/SATargetingRules.h"
#include "SAStrategyRegistrySubsystem.generated.h"

/**
 * 모든 전략 레지스트리 보관 + 데이터 타입 키 검증.
 * 시작 시 파생 클래스를 자동 수집하고, JSON 에 적힌 타입 키가 실제 클래스와 연결되는지 검증한다.
 */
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

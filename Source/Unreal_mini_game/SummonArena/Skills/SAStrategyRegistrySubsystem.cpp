#include "SummonArena/Skills/SAStrategyRegistrySubsystem.h"
#include "SummonArena/Data/SADataSubsystem.h"
#include "SummonArena/Core/SALog.h"

void USAStrategyRegistrySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	USADataSubsystem* Data = Collection.InitializeDependency<USADataSubsystem>();

	TargetingRules.Build();
	SkillEffects.Build();
	AttackBehaviors.Build();
	TargetSelectors.Build();

	UE_LOG(LogSummonArena, Log, TEXT("Strategy registry: %d targeting rules, %d effects, %d attack behaviors, %d target selectors"),
		TargetingRules.Num(), SkillEffects.Num(), AttackBehaviors.Num(), TargetSelectors.Num());

	if (Data)
	{
		// 공격 타입과 타겟 규칙은 같은 BasicAttack 구조체에 있으므로 따로 검사 (KnownAttackTypes = 공격 방식)
		Data->Validate(TargetingRules.GetKeys(), SkillEffects.GetKeys(), AttackBehaviors.GetKeys());
	}
}

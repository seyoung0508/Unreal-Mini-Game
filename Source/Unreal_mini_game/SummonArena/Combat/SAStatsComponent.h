#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SummonArena/Core/SATypes.h"
#include "SAStatsComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FSAOnModifiersChanged);

/** 기본 능력치 + 시간제한 배율(버프/디버프)을 합성해 "현재 능력치"를 제공 */
UCLASS(ClassGroup = (SummonArena), meta = (BlueprintSpawnableComponent))
class UNREAL_MINI_GAME_API USAStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USAStatsComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetBaseStats(const FSAStatBlock& InStats, ESAElement InElement);
	void AddModifier(const FSAStatModifier& Modifier);
	void ClearModifiers();

	const FSAStatBlock& GetBaseStats() const { return BaseStats; }
	ESAElement GetElement() const { return Element; }
	float GetAttack() const;
	float GetDefense() const;
	float GetCritChance() const { return BaseStats.CritChance; }
	bool HasActiveBuff() const;

	FSAOnModifiersChanged OnModifiersChanged;

private:
	struct FActiveModifier
	{
		FSAStatModifier Modifier;
		float RemainingTime = 0.f;
	};

	UPROPERTY(VisibleAnywhere, Category = "Stats") FSAStatBlock BaseStats;
	UPROPERTY(VisibleAnywhere, Category = "Stats") ESAElement Element = ESAElement::Fire;

	TArray<FActiveModifier> ActiveModifiers;
};

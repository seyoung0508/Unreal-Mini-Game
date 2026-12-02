#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Battle/SABattleTypes.h"
#include "SAUnitFactory.generated.h"

class ASAUnit;
class ASACommander;
class USADamageFormula;

/**
 * 정의 데이터 + 전략 레지스트리 + 서비스를 묶어 유닛/지휘관을 스폰하고 초기화한다 (Factory).
 * 유닛 클래스는 카탈로그나 레지스트리를 알 필요가 없다.
 */
UCLASS()
class UNREAL_MINI_GAME_API USAUnitFactory : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(const FSABattleDependencies& InDependencies, USADamageFormula* InFormula, TScriptInterface<ISACombatantQuery> InCombatants);

	ASAUnit* SpawnUnit(UWorld* World, const FSAMonsterDefinition& Definition, int32 Level, ESATeam Team, bool bIsBoss, const FTransform& Transform) const;
	ASACommander* SpawnCommander(UWorld* World, const FTransform& Transform, TScriptInterface<ISABattleCommands> Commands) const;

private:
	FSABattleDependencies Dependencies;
	UPROPERTY() TObjectPtr<USADamageFormula> Formula;
	UPROPERTY() TScriptInterface<ISACombatantQuery> Combatants;
};

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Battle/SABattleTypes.h"
#include "SAUnitFactory.generated.h"

class ASAUnit;
class ASACommander;
class USADamageFormula;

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

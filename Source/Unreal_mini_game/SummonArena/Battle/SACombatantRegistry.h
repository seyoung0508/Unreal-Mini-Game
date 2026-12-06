#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SACombatantRegistry.generated.h"

UCLASS()
class UNREAL_MINI_GAME_API USACombatantRegistry : public UObject, public ISACombatantQuery
{
	GENERATED_BODY()

public:
	void Register(AActor* Combatant);
	void Clear() { Members.Reset(); }
	int32 CountLiving(ESATeam Team) const;
	void GetAll(TArray<AActor*>& OutActors) const;

	virtual void GetLivingCombatants(ESATeam Team, TArray<AActor*>& OutActors) const override;

private:
	TArray<TWeakObjectPtr<AActor>> Members;
};

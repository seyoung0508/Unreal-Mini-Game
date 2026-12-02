#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SACombatantRegistry.generated.h"

/** 전투 참가자 목록 보관 + 생존자 조회 (ISACombatantQuery 구현) */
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

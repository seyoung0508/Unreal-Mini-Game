#include "SummonArena/Battle/SACombatantRegistry.h"
#include "GameFramework/Actor.h"

void USACombatantRegistry::Register(AActor* Combatant)
{
	if (Combatant && Cast<ISACombatant>(Combatant))
	{
		Members.AddUnique(Combatant);
	}
}

void USACombatantRegistry::GetLivingCombatants(ESATeam Team, TArray<AActor*>& OutActors) const
{
	OutActors.Reset();
	for (const TWeakObjectPtr<AActor>& Member : Members)
	{
		AActor* Actor = Member.Get();
		const ISACombatant* Combatant = Cast<ISACombatant>(Actor);
		if (Actor && Combatant && Combatant->GetTeam() == Team && Combatant->IsAlive())
		{
			OutActors.Add(Actor);
		}
	}
}

int32 USACombatantRegistry::CountLiving(ESATeam Team) const
{
	TArray<AActor*> Living;
	GetLivingCombatants(Team, Living);
	return Living.Num();
}

void USACombatantRegistry::GetAll(TArray<AActor*>& OutActors) const
{
	OutActors.Reset();
	for (const TWeakObjectPtr<AActor>& Member : Members)
	{
		if (AActor* Actor = Member.Get())
		{
			OutActors.Add(Actor);
		}
	}
}

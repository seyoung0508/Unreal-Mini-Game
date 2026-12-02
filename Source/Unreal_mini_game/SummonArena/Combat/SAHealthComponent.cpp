#include "SummonArena/Combat/SAHealthComponent.h"
#include "GameFramework/Actor.h"

USAHealthComponent::USAHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USAHealthComponent::InitHealth(float InMaxHealth)
{
	MaxHealth = FMath::Max(1.f, InMaxHealth);
	CurrentHealth = MaxHealth;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

float USAHealthComponent::ApplyDamage(float Amount)
{
	if (!IsAlive() || Amount <= 0.f)
	{
		return 0.f;
	}
	const float Applied = FMath::Min(CurrentHealth, Amount);
	CurrentHealth -= Applied;
	if (CurrentHealth <= KINDA_SMALL_NUMBER)
	{
		CurrentHealth = 0.f;
	}
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	if (CurrentHealth <= 0.f)
	{
		OnDeath.Broadcast(GetOwner());
	}
	return Applied;
}

float USAHealthComponent::ApplyHeal(float Amount)
{
	if (!IsAlive() || Amount <= 0.f)
	{
		return 0.f;
	}
	const float Applied = FMath::Min(MaxHealth - CurrentHealth, Amount);
	CurrentHealth += Applied;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	return Applied;
}

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SAHealthComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FSAOnHealthChanged, float, float);
DECLARE_MULTICAST_DELEGATE_OneParam(FSAOnDeath, AActor*);

UCLASS(ClassGroup = (SummonArena), meta = (BlueprintSpawnableComponent))
class UNREAL_MINI_GAME_API USAHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USAHealthComponent();

	void InitHealth(float InMaxHealth);
	float ApplyDamage(float Amount);
	float ApplyHeal(float Amount);

	bool IsAlive() const { return CurrentHealth > 0.f; }
	float GetCurrent() const { return CurrentHealth; }
	float GetMax() const { return MaxHealth; }
	float GetPercent() const { return MaxHealth > 0.f ? CurrentHealth / MaxHealth : 0.f; }

	FSAOnHealthChanged OnHealthChanged;
	FSAOnDeath OnDeath;

private:
	UPROPERTY(VisibleAnywhere, Category = "Health") float MaxHealth = 1.f;
	UPROPERTY(VisibleAnywhere, Category = "Health") float CurrentHealth = 0.f;
};

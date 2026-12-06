#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAGachaTransaction.generated.h"

class USACurrencyWallet;
class USAMonsterRoster;
class USAPityTracker;
class USAGachaRoller;
class USAGachaPoolSelector;
class USAGachaRateTable;

UENUM(BlueprintType)
enum class ESAGachaError : uint8
{
	None,
	NotInitialized,
	InvalidCount,
	NotEnoughGems,
	PoolEmpty
};

struct FSAGachaDependencies
{
	USACurrencyWallet* Wallet = nullptr;
	USAMonsterRoster* Roster = nullptr;
	USAPityTracker* Pity = nullptr;
	USAGachaRoller* Roller = nullptr;
	USAGachaPoolSelector* Selector = nullptr;
	USAGachaRateTable* Rates = nullptr;

	bool IsValid() const { return Wallet && Roster && Pity && Roller && Selector && Rates; }
};

UCLASS()
class UNREAL_MINI_GAME_API USAGachaTransaction : public UObject
{
	GENERATED_BODY()

public:
	static constexpr int32 MaxPullsPerRequest = 100;

	void Initialize(const FSAGachaDependencies& InDependencies);

	ESAGachaError Execute(int32 Count, FRandomStream& Rng, TArray<FSAGachaResult>& OutResults);

	int32 GetCost(int32 Count) const;

private:
	UPROPERTY() TObjectPtr<USACurrencyWallet> Wallet;
	UPROPERTY() TObjectPtr<USAMonsterRoster> Roster;
	UPROPERTY() TObjectPtr<USAPityTracker> Pity;
	UPROPERTY() TObjectPtr<USAGachaRoller> Roller;
	UPROPERTY() TObjectPtr<USAGachaPoolSelector> Selector;
	UPROPERTY() TObjectPtr<USAGachaRateTable> Rates;
};

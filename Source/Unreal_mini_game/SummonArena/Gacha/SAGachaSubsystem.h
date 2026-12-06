#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SummonArena/Core/SATypes.h"
#include "SummonArena/Gacha/SAGachaTransaction.h"
#include "SummonArena/UI/SAUIInterfaces.h"
#include "SAGachaSubsystem.generated.h"

class USAGachaRateTable;
class USAGachaRoller;
class USAGachaPoolSelector;

DECLARE_MULTICAST_DELEGATE_OneParam(FSAOnGachaPulled, const TArray<FSAGachaResult>&);

UCLASS()
class UNREAL_MINI_GAME_API USAGachaSubsystem : public UGameInstanceSubsystem, public ISAGachaInfo
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	bool TryPull(int32 Count, TArray<FSAGachaResult>& OutResults, FText& OutError);

	const USAGachaRateTable* GetRates() const { return Rates; }

	virtual int32 GetPullCost(int32 Count) const override;
	virtual float GetRarityRate(ESARarity Rarity) const override;
	virtual int32 GetHardPity() const override;

	static FText DescribeError(ESAGachaError Error, int32 Cost, int32 OwnedGems);

	FSAOnGachaPulled OnGachaPulled;

private:
	UPROPERTY() TObjectPtr<USAGachaRateTable> Rates;
	UPROPERTY() TObjectPtr<USAGachaRoller> Roller;
	UPROPERTY() TObjectPtr<USAGachaPoolSelector> Selector;
	UPROPERTY() TObjectPtr<USAGachaTransaction> Transaction;

	FRandomStream Rng;
};

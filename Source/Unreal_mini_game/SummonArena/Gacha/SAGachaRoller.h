#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAGachaRoller.generated.h"

class USAGachaRateTable;

struct FSARarityRoll
{
	ESARarity Rarity = ESARarity::R;
	bool bHardPity = false;
	bool bBatchGuarantee = false;
};

UCLASS()
class UNREAL_MINI_GAME_API USAGachaRoller : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(USAGachaRateTable* InRates);

	TArray<FSARarityRoll> RollBatch(int32 Count, FSAPityState& InOutPity, FRandomStream& Rng) const;

	ESARarity RollSingle(FRandomStream& Rng, ESARarity MinRarity) const;

private:
	UPROPERTY()
	TObjectPtr<USAGachaRateTable> Rates;
};

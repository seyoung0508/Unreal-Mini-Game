#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAGachaRoller.generated.h"

class USAGachaRateTable;

/** 등급 추첨 1회 결과 */
struct FSARarityRoll
{
	ESARarity Rarity = ESARarity::R;
	bool bHardPity = false;
	bool bBatchGuarantee = false;
};

/**
 * 등급 추첨 "규칙"만 담당하는 순수 로직 (재화, 보유, 저장을 모름).
 *  1) 확률표에 따른 등급 추첨
 *  2) 천장: 마지막 SSR 이후 HardPity 번째 뽑기는 SSR 확정, SSR 이 나오면 스택 0
 *  3) N연 보장: N 개 단위 묶음에서 최소 등급 이상이 없으면 묶음의 마지막을 최소 등급으로 올림
 * 확률표와 난수는 외부에서 주입 (DIP) -> 테스트에서 결과를 재현 가능.
 */
UCLASS()
class UNREAL_MINI_GAME_API USAGachaRoller : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(USAGachaRateTable* InRates);

	/** InOutPity 를 갱신한다 (호출자는 복사본을 넘겨 커밋 시점을 제어) */
	TArray<FSARarityRoll> RollBatch(int32 Count, FSAPityState& InOutPity, FRandomStream& Rng) const;

	/** 단일 추첨. MinRarity 미만이면 MinRarity 로 올림 */
	ESARarity RollSingle(FRandomStream& Rng, ESARarity MinRarity) const;

private:
	UPROPERTY()
	TObjectPtr<USAGachaRateTable> Rates;
};

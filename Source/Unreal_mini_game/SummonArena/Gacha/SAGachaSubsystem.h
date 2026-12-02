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

DECLARE_MULTICAST_DELEGATE_OneParam(FSAOnGachaPulled, const TArray<FSAGachaResult>& /*Results*/);

/**
 * 가챠 계층의 조립 루트.
 * 설정 -> 확률표, 데이터 -> 풀 선택기, 프로필 -> 지갑/보유/천장 을 연결해 트랜잭션을 만들고,
 * 성공 시 저장과 변경 알림만 수행한다.
 */
UCLASS()
class UNREAL_MINI_GAME_API USAGachaSubsystem : public UGameInstanceSubsystem, public ISAGachaInfo
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** 실패 시 OutError 에 사용자용 메시지 */
	bool TryPull(int32 Count, TArray<FSAGachaResult>& OutResults, FText& OutError);

	const USAGachaRateTable* GetRates() const { return Rates; }

	// ISAGachaInfo (UI 표시용)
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

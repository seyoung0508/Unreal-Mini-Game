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

/** 트랜잭션이 사용하는 협력 객체 묶음 (모두 외부에서 주입) */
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

/**
 * 뽑기 1건의 "원자적" 실행 순서만 담당.
 *   검사(개수, 잔액) -> 천장 복사본으로 추첨 -> 몬스터 선택
 *   -> [여기까지 실패하면 아무것도 바뀌지 않음] -> 젬 차감 -> 천장 커밋 -> 보유 등록
 * 규칙은 Roller/Selector, 상태는 Wallet/Roster/Pity 가 가진다.
 */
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

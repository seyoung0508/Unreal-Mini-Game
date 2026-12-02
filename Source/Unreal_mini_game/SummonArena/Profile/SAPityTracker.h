#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAPityTracker.generated.h"

/**
 * 천장 스택 보관만 담당.
 * 규칙(몇 회에서 확정인지)은 가챠 롤러가 판단하고, 여기서는 상태를 저장/교체한다.
 * 가챠 트랜잭션은 복사본으로 계산한 뒤 성공 시에만 SetState 로 커밋한다 (원자성).
 */
UCLASS()
class UNREAL_MINI_GAME_API USAPityTracker : public UObject
{
	GENERATED_BODY()

public:
	const FSAPityState& GetState() const { return State; }
	void SetState(const FSAPityState& InState);
	int32 GetPullsSinceSSR() const { return State.PullsSinceSSR; }
	int32 GetTotalPulls() const { return State.TotalPulls; }
	void Reset() { State = FSAPityState(); }

private:
	UPROPERTY()
	FSAPityState State;
};

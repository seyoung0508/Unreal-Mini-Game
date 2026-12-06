#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAPityTracker.generated.h"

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

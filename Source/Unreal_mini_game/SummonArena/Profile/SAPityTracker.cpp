#include "SummonArena/Profile/SAPityTracker.h"

void USAPityTracker::SetState(const FSAPityState& InState)
{
	State.PullsSinceSSR = FMath::Max(0, InState.PullsSinceSSR);
	State.TotalPulls = FMath::Max(0, InState.TotalPulls);
}

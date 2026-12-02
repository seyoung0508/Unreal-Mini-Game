#include "SummonArena/Battle/SAWaveDirector.h"

void USAWaveDirector::Start(int32 InTotalWaves, float FirstDelay)
{
	TotalWaves = FMath::Max(0, InTotalWaves);
	WavesSpawned = 0;
	Countdown = TotalWaves > 0 ? FMath::Max(0.f, FirstDelay) : -1.f;
}

void USAWaveDirector::Stop()
{
	Countdown = -1.f;
}

bool USAWaveDirector::Tick(float DeltaSeconds)
{
	if (Countdown < 0.f)
	{
		return false;
	}
	Countdown -= DeltaSeconds;
	if (Countdown < 0.f)
	{
		Countdown = -1.f;
		return HasMoreWaves();
	}
	return false;
}

void USAWaveDirector::NotifyWaveCleared(float Delay)
{
	if (HasMoreWaves() && Countdown < 0.f)
	{
		Countdown = FMath::Max(0.f, Delay);
	}
}

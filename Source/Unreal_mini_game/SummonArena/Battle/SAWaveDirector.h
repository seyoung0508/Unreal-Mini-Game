#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SAWaveDirector.generated.h"

UCLASS()
class UNREAL_MINI_GAME_API USAWaveDirector : public UObject
{
	GENERATED_BODY()

public:
	void Start(int32 InTotalWaves, float FirstDelay);
	void Stop();

	bool Tick(float DeltaSeconds);
	void MarkSpawned() { ++WavesSpawned; }
	void NotifyWaveCleared(float Delay);

	int32 GetWavesSpawned() const { return WavesSpawned; }
	int32 GetTotalWaves() const { return TotalWaves; }
	bool IsWavePending() const { return Countdown >= 0.f; }
	bool HasMoreWaves() const { return WavesSpawned < TotalWaves; }

private:
	int32 TotalWaves = 0;
	int32 WavesSpawned = 0;
	float Countdown = -1.f;
};

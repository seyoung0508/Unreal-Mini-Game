#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SAWaveDirector.generated.h"

/** 웨이브 "타이밍"만 담당: 언제 다음 웨이브를 내보낼지 (구성은 WaveComposer) */
UCLASS()
class UNREAL_MINI_GAME_API USAWaveDirector : public UObject
{
	GENERATED_BODY()

public:
	void Start(int32 InTotalWaves, float FirstDelay);
	void Stop();

	/** 이번 틱에 웨이브를 스폰해야 하면 true (호출자가 스폰 후 MarkSpawned) */
	bool Tick(float DeltaSeconds);
	void MarkSpawned() { ++WavesSpawned; }
	/** 현재 웨이브의 적이 모두 쓰러짐 -> 다음 웨이브 예약 */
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

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SAProceduralFxSubsystem.generated.h"

struct FSAShapeFxSpec;
struct FSAParticleBurstSpec;

/**
 * ISAFxService / ISAFloatingTextService 구현 (월드 수명).
 * "어떤 연출인지(프리셋)" -> "어떤 도형/파티클 조합인지" 변환만 여기서 한다.
 * 게임 로직은 인터페이스만 알기 때문에, 나중에 Niagara 구현으로 바꿔도 호출부는 수정이 없다 (DIP).
 */
UCLASS()
class UNREAL_MINI_GAME_API USAProceduralFxSubsystem : public UWorldSubsystem, public ISAFxService, public ISAFloatingTextService
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// ISAFxService
	virtual void PlayFx(const FSAFxRequest& Request) override;
	// ISAFloatingTextService
	virtual void ShowText(const FSAFloatingTextRequest& Request) override;

private:
	void SpawnShape(const FVector& Location, const FSAShapeFxSpec& Spec);
	void SpawnParticles(const FVector& Location, const FSAParticleBurstSpec& Spec);

	FRandomStream Rng;
};

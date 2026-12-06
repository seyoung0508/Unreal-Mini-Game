#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SAProceduralFxSubsystem.generated.h"

struct FSAShapeFxSpec;
struct FSAParticleBurstSpec;

UCLASS()
class UNREAL_MINI_GAME_API USAProceduralFxSubsystem : public UWorldSubsystem, public ISAFxService, public ISAFloatingTextService
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void PlayFx(const FSAFxRequest& Request) override;
	virtual void ShowText(const FSAFloatingTextRequest& Request) override;

private:
	void SpawnShape(const FVector& Location, const FSAShapeFxSpec& Spec);
	void SpawnParticles(const FVector& Location, const FSAParticleBurstSpec& Spec);

	FRandomStream Rng;
};

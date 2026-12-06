#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SATypes.h"
#include "SAParticleBurstActor.generated.h"

class UInstancedStaticMeshComponent;

struct FSAParticleBurstSpec
{
	ESAShape Shape = ESAShape::Sphere;
	FLinearColor Color = FLinearColor::White;
	int32 Count = 12;
	float Duration = 0.6f;
	float MinSpeed = 200.f;
	float MaxSpeed = 600.f;
	float UpwardBias = 0.5f;
	float Gravity = -900.f;
	float StartSize = 0.12f;
	float EndSize = 0.f;
};

UCLASS()
class UNREAL_MINI_GAME_API ASAParticleBurstActor : public AActor
{
	GENERATED_BODY()

public:
	ASAParticleBurstActor();

	void InitBurst(const FSAParticleBurstSpec& InSpec, FRandomStream& Rng);
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<UInstancedStaticMeshComponent> Particles;

	struct FParticle
	{
		FVector Position = FVector::ZeroVector;
		FVector Velocity = FVector::ZeroVector;
		FRotator Spin = FRotator::ZeroRotator;
		FRotator Rotation = FRotator::ZeroRotator;
	};
	TArray<FParticle> State;
	FSAParticleBurstSpec Spec;
	float Elapsed = 0.f;
};

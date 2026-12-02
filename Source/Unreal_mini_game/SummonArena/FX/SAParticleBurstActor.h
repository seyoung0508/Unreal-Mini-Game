#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SATypes.h"
#include "SAParticleBurstActor.generated.h"

class UInstancedStaticMeshComponent;

/** 파티클 버스트 사양 */
struct FSAParticleBurstSpec
{
	ESAShape Shape = ESAShape::Sphere;
	FLinearColor Color = FLinearColor::White;
	int32 Count = 12;
	float Duration = 0.6f;
	float MinSpeed = 200.f;
	float MaxSpeed = 600.f;
	/** 0 = 사방, 1 = 위쪽 반구, 그 사이 = 위로 치우침 */
	float UpwardBias = 0.5f;
	float Gravity = -900.f;
	float StartSize = 0.12f;
	float EndSize = 0.f;
};

/**
 * Niagara 에셋 없이 코드로 만드는 파티클.
 * 인스턴스드 스태틱 메시(작은 기본 도형 N개)를 한 번의 드로우로 그리고,
 * 각 입자의 속도/중력/크기를 매 틱 직접 적분한다.
 */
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

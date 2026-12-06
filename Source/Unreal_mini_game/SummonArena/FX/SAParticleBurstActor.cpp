#include "SummonArena/FX/SAParticleBurstActor.h"
#include "SummonArena/Core/SAAssets.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Materials/MaterialInstanceDynamic.h"

ASAParticleBurstActor::ASAParticleBurstActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Particles = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Particles"));
	Particles->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	Particles->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Particles->SetCastShadow(false);
	Particles->SetGenerateOverlapEvents(false);
	RootComponent = Particles;

	InitialLifeSpan = 5.f;
}

void ASAParticleBurstActor::InitBurst(const FSAParticleBurstSpec& InSpec, FRandomStream& Rng)
{
	Spec = InSpec;
	Spec.Duration = FMath::Max(0.05f, Spec.Duration);
	Elapsed = 0.f;

	Particles->SetStaticMesh(SAAssets::GetMesh(Spec.Shape));
	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(SAAssets::GetBaseMaterial(), this);
	if (MID)
	{
		MID->SetVectorParameterValue(TEXT("Color"), Spec.Color);
		Particles->SetMaterial(0, MID);
	}

	const int32 Count = FMath::Clamp(Spec.Count, 1, 128);
	State.SetNum(Count);
	for (FParticle& Particle : State)
	{
		FVector Direction = Rng.GetUnitVector();
		Direction.Z = FMath::Lerp(Direction.Z, FMath::Abs(Direction.Z), Spec.UpwardBias);
		Particle.Velocity = Direction.GetSafeNormal() * Rng.FRandRange(Spec.MinSpeed, Spec.MaxSpeed);
		Particle.Spin = FRotator(Rng.FRandRange(-360.f, 360.f), Rng.FRandRange(-360.f, 360.f), 0.f);
		Particles->AddInstance(FTransform(FRotator::ZeroRotator, FVector::ZeroVector, FVector(Spec.StartSize)));
	}
}

void ASAParticleBurstActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (State.Num() == 0)
	{
		return;
	}

	Elapsed += DeltaSeconds;
	const float Alpha = FMath::Clamp(Elapsed / Spec.Duration, 0.f, 1.f);
	const float Size = FMath::Max(0.001f, FMath::Lerp(Spec.StartSize, Spec.EndSize, Alpha));

	for (int32 Index = 0; Index < State.Num(); ++Index)
	{
		FParticle& Particle = State[Index];
		Particle.Velocity.Z += Spec.Gravity * DeltaSeconds;
		Particle.Velocity *= FMath::Max(0.f, 1.f - 1.5f * DeltaSeconds);
		Particle.Position += Particle.Velocity * DeltaSeconds;
		Particle.Rotation += Particle.Spin * DeltaSeconds;

		const bool bLast = Index == State.Num() - 1;
		// 조각마다 속도와 중력을 직접 계산해서 위치를 갱신했습니다.
		Particles->UpdateInstanceTransform(Index, FTransform(Particle.Rotation, Particle.Position, FVector(Size)), false, bLast, true);
	}

	if (Alpha >= 1.f)
	{
		Destroy();
	}
}

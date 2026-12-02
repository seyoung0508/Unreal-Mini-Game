#include "SummonArena/FX/SAProceduralFxSubsystem.h"
#include "SummonArena/FX/SAFloatingTextActor.h"
#include "SummonArena/FX/SAFxActor.h"
#include "SummonArena/FX/SAParticleBurstActor.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"

void USAProceduralFxSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Rng.Initialize(static_cast<int32>(FPlatformTime::Cycles()));
}

void USAProceduralFxSubsystem::SpawnShape(const FVector& Location, const FSAShapeFxSpec& Spec)
{
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	if (ASAFxActor* Fx = GetWorld()->SpawnActor<ASAFxActor>(ASAFxActor::StaticClass(), Location, FRotator::ZeroRotator, Params))
	{
		Fx->InitFx(Spec);
	}
}

void USAProceduralFxSubsystem::SpawnParticles(const FVector& Location, const FSAParticleBurstSpec& Spec)
{
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	if (ASAParticleBurstActor* Burst = GetWorld()->SpawnActor<ASAParticleBurstActor>(ASAParticleBurstActor::StaticClass(), Location, FRotator::ZeroRotator, Params))
	{
		Burst->InitBurst(Spec, Rng);
	}
}

void USAProceduralFxSubsystem::PlayFx(const FSAFxRequest& Request)
{
	if (!GetWorld())
	{
		return;
	}
	const FVector& At = Request.Location;
	const FLinearColor& Color = Request.Color;
	const float S = FMath::Max(0.1f, Request.Scale);

	FSAShapeFxSpec Shape;
	Shape.Color = Color;
	FSAParticleBurstSpec Particles;
	Particles.Color = Color;

	switch (Request.Preset)
	{
	case ESAFxPreset::HitSpark:
		Shape.Duration = 0.18f;
		Shape.StartScale = FVector(0.1f * S);
		Shape.EndScale = FVector(0.6f * S);
		Shape.LightIntensity = 15.f;
		Shape.LightRadius = 250.f;
		SpawnShape(At, Shape);
		Particles.Count = 6;
		Particles.Duration = 0.35f;
		Particles.MinSpeed = 300.f;
		Particles.MaxSpeed = 700.f;
		Particles.StartSize = 0.06f * S;
		Particles.Shape = ESAShape::Cube;
		SpawnParticles(At, Particles);
		break;

	case ESAFxPreset::Shockwave:
	{
		const float Radius = 100.f * S;
		Shape.Shape = ESAShape::Cylinder;
		Shape.Duration = 0.45f;
		Shape.StartScale = FVector(0.2f, 0.2f, 0.04f);
		Shape.EndScale = FVector(Radius / 50.f, Radius / 50.f, 0.04f); // 실린더 지름 100 -> scale = 2R/100
		Shape.LightIntensity = 60.f;
		Shape.LightRadius = Radius * 2.f;
		SpawnShape(FVector(At.X, At.Y, 5.f), Shape);
		Particles.Count = 16;
		Particles.Duration = 0.6f;
		Particles.UpwardBias = 1.f;
		Particles.MinSpeed = 250.f;
		Particles.MaxSpeed = 500.f;
		SpawnParticles(FVector(At.X, At.Y, 20.f), Particles);
		break;
	}

	case ESAFxPreset::SummonPillar:
		Shape.Shape = ESAShape::Cylinder;
		Shape.Duration = 1.2f;
		Shape.StartScale = FVector(2.2f * S, 2.2f * S, 0.5f);
		Shape.EndScale = FVector(0.25f * S, 0.25f * S, 30.f);
		Shape.LightIntensity = 300.f;
		Shape.LightRadius = 1600.f;
		SpawnShape(At, Shape);
		Particles.Count = 30;
		Particles.Duration = 1.2f;
		Particles.UpwardBias = 1.f;
		Particles.Gravity = 300.f;
		Particles.MinSpeed = 150.f;
		Particles.MaxSpeed = 450.f;
		Particles.StartSize = 0.1f;
		SpawnParticles(At, Particles);
		break;

	case ESAFxPreset::Heal:
		Shape.Duration = 0.8f;
		Shape.StartScale = FVector(0.9f);
		Shape.EndScale = FVector(0.1f);
		Shape.Velocity = FVector(0.f, 0.f, 220.f);
		Shape.LightIntensity = 40.f;
		SpawnShape(At, Shape);
		Particles.Shape = ESAShape::Cube;
		Particles.Count = 10;
		Particles.Duration = 0.9f;
		Particles.UpwardBias = 1.f;
		Particles.Gravity = 400.f;
		Particles.MinSpeed = 60.f;
		Particles.MaxSpeed = 160.f;
		Particles.StartSize = 0.08f;
		SpawnParticles(At, Particles);
		break;

	case ESAFxPreset::Buff:
		Shape.Shape = ESAShape::Cone;
		Shape.Duration = 0.9f;
		Shape.StartScale = FVector(0.8f, 0.8f, 0.3f);
		Shape.EndScale = FVector(0.2f, 0.2f, 1.6f);
		Shape.Velocity = FVector(0.f, 0.f, 180.f);
		Shape.LightIntensity = 40.f;
		SpawnShape(At, Shape);
		Particles.Shape = ESAShape::Cone;
		Particles.Count = 8;
		Particles.Duration = 0.8f;
		Particles.UpwardBias = 1.f;
		Particles.Gravity = 200.f;
		Particles.MinSpeed = 80.f;
		Particles.MaxSpeed = 200.f;
		Particles.StartSize = 0.1f;
		SpawnParticles(At, Particles);
		break;

	case ESAFxPreset::Death:
		Shape.Duration = 0.5f;
		Shape.StartScale = FVector(0.3f * S);
		Shape.EndScale = FVector(2.2f * S);
		Shape.LightIntensity = 60.f;
		SpawnShape(At, Shape);
		Particles.Shape = ESAShape::Cube;
		Particles.Count = 24;
		Particles.Duration = 0.9f;
		Particles.MinSpeed = 300.f;
		Particles.MaxSpeed = 800.f;
		Particles.StartSize = 0.12f * S;
		SpawnParticles(At, Particles);
		break;

	case ESAFxPreset::None:
		break;

	case ESAFxPreset::Burst:
	default:
		Shape.Duration = 0.35f;
		Shape.StartScale = FVector(0.15f * S);
		Shape.EndScale = FVector(1.1f * S);
		Shape.LightIntensity = 25.f * S;
		Shape.LightRadius = 300.f * S;
		SpawnShape(At, Shape);
		Particles.Count = 12;
		SpawnParticles(At, Particles);
		break;
	}
}

void USAProceduralFxSubsystem::ShowText(const FSAFloatingTextRequest& Request)
{
	if (!GetWorld())
	{
		return;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	if (ASAFloatingTextActor* Actor = GetWorld()->SpawnActor<ASAFloatingTextActor>(ASAFloatingTextActor::StaticClass(), Request.Location, FRotator::ZeroRotator, Params))
	{
		const FVector Drift(Rng.FRandRange(-20.f, 20.f), Rng.FRandRange(-40.f, 40.f), 140.f);
		Actor->InitText(Request.Text, Request.Color, Request.Scale, Request.Lifetime, Drift);
	}
}

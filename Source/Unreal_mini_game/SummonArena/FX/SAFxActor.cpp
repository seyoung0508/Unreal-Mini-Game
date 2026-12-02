#include "SummonArena/FX/SAFxActor.h"
#include "SummonArena/Core/SAAssets.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"

ASAFxActor::ASAFxActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = SAAssets::CreateVisualPart(this, Root, TEXT("Mesh"));
	Mesh->SetCastShadow(false);

	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	Light->SetupAttachment(Root);
	Light->SetIntensityUnits(ELightUnits::Candelas);
	Light->SetIntensity(0.f);
	Light->SetCastShadows(false);

	InitialLifeSpan = 6.f; // 안전장치
}

void ASAFxActor::InitFx(const FSAShapeFxSpec& InSpec)
{
	Spec = InSpec;
	Spec.Duration = FMath::Max(0.05f, Spec.Duration);
	Elapsed = 0.f;
	bInitialized = true;

	SAAssets::ApplyShape(Mesh, Spec.Shape, Spec.Color);
	Mesh->SetRelativeScale3D(Spec.StartScale);
	Light->SetLightColor(Spec.Color);
	Light->SetAttenuationRadius(Spec.LightRadius);
	Light->SetIntensity(Spec.LightIntensity);
}

void ASAFxActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bInitialized)
	{
		return;
	}

	Elapsed += DeltaSeconds;
	const float Alpha = FMath::Clamp(Elapsed / Spec.Duration, 0.f, 1.f);
	const float Eased = 1.f - FMath::Square(1.f - Alpha);

	Mesh->SetRelativeScale3D(FMath::Lerp(Spec.StartScale, Spec.EndScale, Eased));
	// 머티리얼 페이드: 마지막 40% 구간에서 색이 어두워짐
	const float Fade = Alpha > 0.6f ? 1.f - (Alpha - 0.6f) / 0.4f : 1.f;
	SAAssets::ApplyColor(Mesh, Spec.Color * Fade);
	Light->SetIntensity(Spec.LightIntensity * (1.f - Alpha));
	if (!Spec.Velocity.IsNearlyZero())
	{
		AddActorWorldOffset(Spec.Velocity * DeltaSeconds);
	}
	if (Alpha >= 1.f)
	{
		Destroy();
	}
}

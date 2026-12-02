#include "SummonArena/Units/SAHitFlashComponent.h"
#include "SummonArena/Core/SAAssets.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

USAHitFlashComponent::USAHitFlashComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void USAHitFlashComponent::RegisterParts(const TArray<UStaticMeshComponent*>& InParts, const TArray<FLinearColor>& InBaseColors, USceneComponent* InPulseTarget, float InBaseScale)
{
	Parts.Reset();
	for (UStaticMeshComponent* Part : InParts)
	{
		Parts.Add(Part);
	}
	BaseColors = InBaseColors;
	PulseTarget = InPulseTarget;
	BaseScale = InBaseScale;
}

void USAHitFlashComponent::Flash(const FLinearColor& FlashColor, float Duration, float PulseStrength)
{
	CurrentFlashColor = FlashColor;
	FlashDuration = FMath::Max(0.01f, Duration);
	FlashRemaining = FlashDuration;
	Pulse = PulseStrength;
	ApplyBlend(1.f);
	SetComponentTickEnabled(true);
}

void USAHitFlashComponent::ApplyBlend(float Alpha)
{
	for (int32 Index = 0; Index < Parts.Num(); ++Index)
	{
		if (UStaticMeshComponent* Part = Parts[Index].Get())
		{
			const FLinearColor Base = BaseColors.IsValidIndex(Index) ? BaseColors[Index] : FLinearColor::White;
			SAAssets::ApplyColor(Part, FMath::Lerp(Base, CurrentFlashColor, Alpha));
		}
	}
	if (USceneComponent* Target = PulseTarget.Get())
	{
		Target->SetRelativeScale3D(FVector(BaseScale * (1.f + Pulse * Alpha)));
	}
}

void USAHitFlashComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	FlashRemaining -= DeltaTime;
	const float Alpha = FMath::Clamp(FlashRemaining / FlashDuration, 0.f, 1.f);
	ApplyBlend(Alpha);
	if (Alpha <= 0.f)
	{
		SetComponentTickEnabled(false);
	}
}

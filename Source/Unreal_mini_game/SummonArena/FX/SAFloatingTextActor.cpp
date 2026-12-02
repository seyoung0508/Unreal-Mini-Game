#include "SummonArena/FX/SAFloatingTextActor.h"
#include "SummonArena/FX/SACameraFacing.h"
#include "Components/TextRenderComponent.h"

ASAFloatingTextActor::ASAFloatingTextActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Text = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Text"));
	Text->SetHorizontalAlignment(EHTA_Center);
	Text->SetVerticalAlignment(EVRTA_TextCenter);
	Text->SetWorldSize(40.f);
	Text->SetCastShadow(false);
	RootComponent = Text;

	InitialLifeSpan = 5.f;
}

void ASAFloatingTextActor::InitText(const FString& InText, const FLinearColor& Color, float Scale, float InLifetime, const FVector& InDrift)
{
	Text->SetText(FText::FromString(InText));
	Text->SetTextRenderColor(Color.ToFColor(true));
	BaseScale = Scale;
	Lifetime = FMath::Max(0.1f, InLifetime);
	Drift = InDrift;
	SetActorScale3D(FVector(BaseScale * 0.6f));
	SACameraFacing::FaceCamera(Text);
}

void ASAFloatingTextActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age += DeltaSeconds;

	AddActorWorldOffset(Drift * DeltaSeconds);
	SACameraFacing::FaceCamera(Text);

	const float Alpha = Age / Lifetime;
	const float Pop = Alpha < 0.15f ? FMath::Lerp(0.6f, 1.15f, Alpha / 0.15f) : 1.f;
	const float Fade = Alpha > 0.7f ? FMath::Lerp(1.f, 0.f, (Alpha - 0.7f) / 0.3f) : 1.f;
	SetActorScale3D(FVector(FMath::Max(0.01f, BaseScale * Pop * Fade)));

	if (Age >= Lifetime)
	{
		Destroy();
	}
}

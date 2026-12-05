#include "SummonArena/FX/SAFloatingTextActor.h"
#include "SummonArena/FX/SAWorldTextComponent.h"

namespace
{
	constexpr int32 GFloatingBaseFontSize = 22;
}

ASAFloatingTextActor::ASAFloatingTextActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	Text = CreateDefaultSubobject<USAWorldTextComponent>(TEXT("Text"));
	Text->SetupAttachment(Root);

	InitialLifeSpan = 5.f;
}

void ASAFloatingTextActor::InitText(const FString& InText, const FLinearColor& Color, float Scale, float InLifetime, const FVector& InDrift)
{
	BaseScale = FMath::Max(0.1f, Scale);
	Lifetime = FMath::Max(0.1f, InLifetime);
	Drift = InDrift;
	// 화면 공간 텍스트이므로 크기는 폰트 크기로 표현
	Text->SetWorldText(InText, Color, FMath::RoundToInt(GFloatingBaseFontSize * BaseScale));
	Text->SetPresentation(0.6f, 1.f);
}

void ASAFloatingTextActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age += DeltaSeconds;
	AddActorWorldOffset(Drift * DeltaSeconds);

	const float Alpha = Age / Lifetime;
	const float Pop = Alpha < 0.15f ? FMath::Lerp(0.6f, 1.15f, Alpha / 0.15f) : 1.f;
	const float Fade = Alpha > 0.7f ? FMath::Lerp(1.f, 0.f, (Alpha - 0.7f) / 0.3f) : 1.f;
	Text->SetPresentation(Pop * FMath::Max(0.3f, Fade), Fade);

	if (Age >= Lifetime)
	{
		Destroy();
	}
}

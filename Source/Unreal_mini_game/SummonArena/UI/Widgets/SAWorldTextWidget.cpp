#include "SummonArena/UI/Widgets/SAWorldTextWidget.h"
#include "SummonArena/Core/SAFonts.h"
#include "Components/TextBlock.h"

UWidget* USAWorldTextWidget::BuildRoot()
{
	Label = MakeText(PendingText, PendingFontSize, PendingColor);
	Label->SetJustification(ETextJustify::Center);
	Label->SetShadowOffset(FVector2D(2.f, 2.f));
	Label->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.85f));
	return Label;
}

void USAWorldTextWidget::SetWorldLabel(const FString& InText, const FLinearColor& InColor, int32 InFontSize)
{
	PendingText = InText;
	PendingColor = InColor;
	PendingFontSize = InFontSize;
	EnsureBuilt();
	Apply();
}

void USAWorldTextWidget::Apply()
{
	if (!Label)
	{
		return;
	}
	SetLabel(Label, PendingText);
	SetTextColor(Label, PendingColor);
	Label->SetFont(SAFonts::Make(PendingFontSize));
}

void USAWorldTextWidget::SetPresentation(float Scale, float Opacity)
{
	if (Label)
	{
		Label->SetRenderScale(FVector2D(FMath::Max(0.01f, Scale)));
		Label->SetRenderOpacity(FMath::Clamp(Opacity, 0.f, 1.f));
	}
}

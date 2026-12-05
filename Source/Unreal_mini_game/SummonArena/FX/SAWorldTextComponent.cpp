#include "SummonArena/FX/SAWorldTextComponent.h"
#include "SummonArena/UI/Widgets/SAWorldTextWidget.h"

USAWorldTextComponent::USAWorldTextComponent()
{
	SetWidgetSpace(EWidgetSpace::Screen);
	SetDrawAtDesiredSize(true);
	SetPivot(FVector2D(0.5f, 0.5f));
	SetWidgetClass(USAWorldTextWidget::StaticClass());
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetGenerateOverlapEvents(false);
	SetCastShadow(false);
}

void USAWorldTextComponent::SetWorldText(const FString& InText, const FLinearColor& InColor, int32 InFontSize)
{
	Text = InText;
	Color = InColor;
	FontSize = InFontSize;
	ApplyToWidget();
}

void USAWorldTextComponent::SetPresentation(float Scale, float Opacity)
{
	PresentationScale = Scale;
	PresentationOpacity = Opacity;
	if (USAWorldTextWidget* TextWidget = Cast<USAWorldTextWidget>(GetUserWidgetObject()))
	{
		TextWidget->SetPresentation(PresentationScale, PresentationOpacity);
	}
}

void USAWorldTextComponent::InitWidget()
{
	Super::InitWidget();
	ApplyToWidget();
}

void USAWorldTextComponent::ApplyToWidget()
{
	if (USAWorldTextWidget* TextWidget = Cast<USAWorldTextWidget>(GetUserWidgetObject()))
	{
		TextWidget->SetWorldLabel(Text, Color, FontSize);
		TextWidget->SetPresentation(PresentationScale, PresentationOpacity);
	}
}

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "SAWorldTextComponent.generated.h"

UCLASS(ClassGroup = (SummonArena))
class UNREAL_MINI_GAME_API USAWorldTextComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	USAWorldTextComponent();

	void SetWorldText(const FString& InText, const FLinearColor& InColor, int32 InFontSize = 16);
	void SetPresentation(float Scale, float Opacity);

	virtual void InitWidget() override;

private:
	void ApplyToWidget();

	FString Text;
	FLinearColor Color = FLinearColor::White;
	int32 FontSize = 16;
	float PresentationScale = 1.f;
	float PresentationOpacity = 1.f;
};

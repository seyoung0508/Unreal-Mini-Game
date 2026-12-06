#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAWorldTextWidget.generated.h"

class UTextBlock;

UCLASS()
class UNREAL_MINI_GAME_API USAWorldTextWidget : public USAWidgetBase
{
	GENERATED_BODY()

public:
	void SetWorldLabel(const FString& InText, const FLinearColor& InColor, int32 InFontSize);
	void SetPresentation(float Scale, float Opacity);

protected:
	virtual UWidget* BuildRoot() override;

private:
	void Apply();

	UPROPERTY() TObjectPtr<UTextBlock> Label;
	FString PendingText;
	FLinearColor PendingColor = FLinearColor::White;
	int32 PendingFontSize = 16;
};

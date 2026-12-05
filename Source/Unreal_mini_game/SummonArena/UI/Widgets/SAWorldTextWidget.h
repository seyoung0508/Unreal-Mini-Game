#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAWorldTextWidget.generated.h"

class UTextBlock;

/** 월드 공간 텍스트 1줄 (이름표, 데미지 숫자, 배너). 한글 폰트를 쓰기 위해 TextRender 대신 UMG 사용 */
UCLASS()
class UNREAL_MINI_GAME_API USAWorldTextWidget : public USAWidgetBase
{
	GENERATED_BODY()

public:
	void SetWorldLabel(const FString& InText, const FLinearColor& InColor, int32 InFontSize);
	/** 등장/소멸 연출용 크기·투명도 */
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

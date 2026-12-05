#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "SAWorldTextComponent.generated.h"

/**
 * 월드 위치에 붙는 텍스트 (화면 공간, 항상 카메라를 향함).
 * 이름표 / 아이템 라벨 / 데미지 팝업이 공통으로 사용한다.
 * 위젯이 아직 생성되지 않았을 때 들어온 값은 보관했다가 InitWidget 에서 적용한다.
 */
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

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Layout/Margin.h"
#include "Widgets/Layout/Anchors.h"
#include "SummonArena/UI/SAScreenContext.h"
#include "SAWidgetBase.generated.h"

class UCanvasPanel;
class UCanvasPanelSlot;
class UTextBlock;
class UBorder;
class UVerticalBox;
class UHorizontalBox;
class UProgressBar;
class USizeBox;
class USACallbackButton;

/**
 * 모든 화면의 공통 베이스.
 * WidgetBlueprint(.uasset) 없이 WidgetTree 에 C++ 로 위젯을 조립한다 -> 프로젝트 용량 0.
 *   Template Method: 파생 클래스는 BuildCanvas(레이아웃) 와 Refresh(데이터 반영)만 구현.
 * 데이터는 FSAScreenContext 의 인터페이스로만 읽는다 (DIP).
 */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetScreenContext(const FSAScreenContext& InContext);
	/** 위젯 트리가 없으면 생성 (Setup 함수에서 먼저 호출해도 안전) */
	void EnsureBuilt();

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;

	virtual UWidget* BuildRoot();
	virtual void BuildCanvas(UCanvasPanel* Canvas) {}
	/** 컨텍스트 데이터 -> 위젯 반영 (NativeConstruct, SetScreenContext 후 호출) */
	virtual void Refresh() {}

	const FSAScreenContext& GetContext() const { return Context; }
	ISAGameFlow* GetFlow() const { return Context.Flow.GetInterface(); }

	template <typename TWidget>
	TWidget* Make(FName Name = NAME_None)
	{
		return WidgetTree->ConstructWidget<TWidget>(TWidget::StaticClass(), Name);
	}

	// ---- 레이아웃 헬퍼 ----
	UTextBlock* MakeText(const FString& Text, int32 FontSize, const FLinearColor& Color = FLinearColor::White);
	USACallbackButton* MakeButton(const FString& Label, TFunction<void()> OnClick, const FLinearColor& Color = FLinearColor(0.1f, 0.25f, 0.6f), int32 FontSize = 22);
	UBorder* MakePanel(UWidget* Content, const FLinearColor& Color, const FMargin& InPadding = FMargin(16.f));
	UProgressBar* MakeBar(const FLinearColor& FillColor);
	USizeBox* MakeSized(UWidget* Content, float Width, float Height);
	UVerticalBox* MakeVBox();
	UHorizontalBox* MakeHBox();

	static UCanvasPanelSlot* Place(UCanvasPanel* Canvas, UWidget* Widget, const FAnchors& Anchors, const FVector2D& Alignment,
		const FVector2D& Position, const FVector2D& Size = FVector2D::ZeroVector);
	static void AddToVBox(UVerticalBox* Box, UWidget* Child, const FMargin& InPadding = FMargin(0.f, 4.f));
	static void AddToHBox(UHorizontalBox* Box, UWidget* Child, const FMargin& InPadding = FMargin(4.f, 0.f));
	static void SetLabel(UTextBlock* Text, const FString& Value);
	static void SetTextColor(UTextBlock* Text, const FLinearColor& Color);

	// ---- 공통 색상 ----
	static FLinearColor PanelColor() { return FLinearColor(0.02f, 0.03f, 0.07f, 0.78f); }
	static FLinearColor Gold() { return FLinearColor(1.f, 0.82f, 0.3f); }
	static FLinearColor SoftGray() { return FLinearColor(0.7f, 0.74f, 0.82f); }
	static FLinearColor GemColor() { return FLinearColor(0.55f, 0.9f, 1.f); }

private:
	FSAScreenContext Context;
	bool bBuilding = false;
};

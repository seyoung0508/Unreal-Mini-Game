#include "SummonArena/UI/SAWidgetBase.h"
#include "SummonArena/UI/Widgets/SACallbackButton.h"
#include "SummonArena/Core/SAFonts.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

void USAWidgetBase::SetScreenContext(const FSAScreenContext& InContext)
{
	Context = InContext;
	EnsureBuilt();
	Refresh();
}

// 위젯 블루프린트 없이 코드로 위젯 트리를 조립했습니다.
TSharedRef<SWidget> USAWidgetBase::RebuildWidget()
{
	EnsureBuilt();
	return Super::RebuildWidget();
}

void USAWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	Refresh();
}

void USAWidgetBase::EnsureBuilt()
{
	if (bBuilding || !WidgetTree || WidgetTree->RootWidget)
	{
		return;
	}
	bBuilding = true;
	WidgetTree->RootWidget = BuildRoot();
	bBuilding = false;
}

UWidget* USAWidgetBase::BuildRoot()
{
	UCanvasPanel* Canvas = Make<UCanvasPanel>(TEXT("RootCanvas"));
	BuildCanvas(Canvas);
	return Canvas;
}

UTextBlock* USAWidgetBase::MakeText(const FString& Text, int32 FontSize, const FLinearColor& Color)
{
	UTextBlock* Block = Make<UTextBlock>();
	Block->SetText(FText::FromString(Text));
	Block->SetFont(SAFonts::Make(FontSize));
	Block->SetColorAndOpacity(FSlateColor(Color));
	Block->SetShadowOffset(FVector2D(1.5f, 1.5f));
	Block->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.6f));
	return Block;
}

USACallbackButton* USAWidgetBase::MakeButton(const FString& Label, TFunction<void()> OnClick, const FLinearColor& Color, int32 FontSize)
{
	USACallbackButton* Button = Make<USACallbackButton>();
	Button->SetBackgroundColor(Color);
	UTextBlock* LabelText = MakeText(Label, FontSize);
	LabelText->SetJustification(ETextJustify::Center);
	Button->SetContent(LabelText);
	Button->SetCallback(MoveTemp(OnClick));
	return Button;
}

UBorder* USAWidgetBase::MakePanel(UWidget* Content, const FLinearColor& Color, const FMargin& InPadding)
{
	UBorder* Border = Make<UBorder>();
	Border->SetBrushColor(Color);
	Border->SetPadding(InPadding);
	if (Content)
	{
		Border->SetContent(Content);
	}
	return Border;
}

UProgressBar* USAWidgetBase::MakeBar(const FLinearColor& FillColor)
{
	UProgressBar* Bar = Make<UProgressBar>();
	Bar->SetFillColorAndOpacity(FillColor);
	Bar->SetPercent(1.f);
	return Bar;
}

USizeBox* USAWidgetBase::MakeSized(UWidget* Content, float Width, float Height)
{
	USizeBox* Box = Make<USizeBox>();
	if (Width > 0.f)
	{
		Box->SetWidthOverride(Width);
	}
	if (Height > 0.f)
	{
		Box->SetHeightOverride(Height);
	}
	if (Content)
	{
		Box->SetContent(Content);
	}
	return Box;
}

UVerticalBox* USAWidgetBase::MakeVBox()
{
	return Make<UVerticalBox>();
}

UHorizontalBox* USAWidgetBase::MakeHBox()
{
	return Make<UHorizontalBox>();
}

UCanvasPanelSlot* USAWidgetBase::Place(UCanvasPanel* Canvas, UWidget* Widget, const FAnchors& Anchors, const FVector2D& Alignment,
	const FVector2D& Position, const FVector2D& Size)
{
	UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(Widget);
	CanvasSlot->SetAnchors(Anchors);
	CanvasSlot->SetAlignment(Alignment);
	CanvasSlot->SetPosition(Position);
	if (Size.IsNearlyZero())
	{
		CanvasSlot->SetAutoSize(true);
	}
	else
	{
		CanvasSlot->SetSize(Size);
	}
	return CanvasSlot;
}

void USAWidgetBase::AddToVBox(UVerticalBox* Box, UWidget* Child, const FMargin& InPadding)
{
	UVerticalBoxSlot* BoxSlot = Box->AddChildToVerticalBox(Child);
	BoxSlot->SetPadding(InPadding);
	BoxSlot->SetHorizontalAlignment(HAlign_Fill);
}

void USAWidgetBase::AddToHBox(UHorizontalBox* Box, UWidget* Child, const FMargin& InPadding)
{
	UHorizontalBoxSlot* BoxSlot = Box->AddChildToHorizontalBox(Child);
	BoxSlot->SetPadding(InPadding);
	BoxSlot->SetVerticalAlignment(VAlign_Fill);
}

void USAWidgetBase::SetLabel(UTextBlock* Text, const FString& Value)
{
	if (Text)
	{
		Text->SetText(FText::FromString(Value));
	}
}

void USAWidgetBase::SetTextColor(UTextBlock* Text, const FLinearColor& Color)
{
	if (Text)
	{
		Text->SetColorAndOpacity(FSlateColor(Color));
	}
}

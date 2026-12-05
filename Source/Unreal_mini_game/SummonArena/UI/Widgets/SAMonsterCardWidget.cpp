#include "SummonArena/UI/Widgets/SAMonsterCardWidget.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/UI/Widgets/SACallbackButton.h"
#include "Components/Border.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

FString USAMonsterCardWidget::RoleInitial(ESARole Role)
{
	switch (Role)
	{
	case ESARole::Tank:    return TEXT("T");
	case ESARole::Shooter: return TEXT("S");
	case ESARole::Healer:  return TEXT("H");
	case ESARole::Striker:
	default:               return TEXT("A");
	}
}

void USAMonsterCardWidget::SetCard(const FSAMonsterCardView& InView, TFunction<void()> InOnClick)
{
	// 카드는 생성 직후 한 번만 구성되므로, 트리가 만들어지기 전에 값을 저장해 둔다
	View = InView;
	OnClick = MoveTemp(InOnClick);
	EnsureBuilt();
}

UWidget* USAMonsterCardWidget::BuildRoot()
{
	const FLinearColor RarityColor = SAStyle::RarityColor(View.Rarity);
	const FLinearColor ElementColor = SAStyle::ElementColor(View.Element);

	UVerticalBox* Content = MakeVBox();

	UTextBlock* RarityText = MakeText(SAText::Rarity(View.Rarity), View.Rarity == ESARarity::SSR ? 26 : 22, RarityColor);
	RarityText->SetJustification(ETextJustify::Center);
	AddToVBox(Content, RarityText, FMargin(0.f, 0.f, 0.f, 2.f));

	// 아이콘: 속성색 사각형 + 역할 머리글자
	UTextBlock* IconText = MakeText(RoleInitial(View.Role), 26, FLinearColor::White);
	IconText->SetJustification(ETextJustify::Center);
	UBorder* Icon = MakePanel(IconText, ElementColor * 0.85f, FMargin(4.f));
	Icon->SetHorizontalAlignment(HAlign_Center);
	Icon->SetVerticalAlignment(VAlign_Center);
	USizeBox* IconBox = MakeSized(Icon, 56.f, 56.f);
	if (UVerticalBoxSlot* IconSlot = Content->AddChildToVerticalBox(IconBox))
	{
		IconSlot->SetHorizontalAlignment(HAlign_Center);
		IconSlot->SetPadding(FMargin(0.f, 2.f));
	}

	UTextBlock* NameText = MakeText(View.Name, 16);
	NameText->SetJustification(ETextJustify::Center);
	AddToVBox(Content, NameText);

	UTextBlock* DetailText = MakeText(FString::Printf(TEXT("Lv.%d  %s"), View.Level, *SAText::Element(View.Element)), 13, ElementColor);
	DetailText->SetJustification(ETextJustify::Center);
	AddToVBox(Content, DetailText);

	if (!View.Badge.IsEmpty())
	{
		UTextBlock* BadgeText = MakeText(View.Badge, 15, View.BadgeColor);
		BadgeText->SetJustification(ETextJustify::Center);
		AddToVBox(Content, BadgeText, FMargin(0.f, 4.f, 0.f, 0.f));
	}
	if (!View.Footer.IsEmpty())
	{
		UTextBlock* FooterText = MakeText(View.Footer, 12, SoftGray());
		FooterText->SetJustification(ETextJustify::Center);
		AddToVBox(Content, FooterText);
	}

	const FLinearColor InnerColor = View.bHighlighted ? FLinearColor(0.08f, 0.12f, 0.25f, 0.97f) : FLinearColor(0.03f, 0.04f, 0.09f, 0.95f);
	UBorder* Inner = MakePanel(Content, InnerColor, FMargin(8.f));
	FLinearColor Frame = View.bHighlighted ? Gold() : RarityColor * (View.Rarity == ESARarity::R ? 0.55f : 0.95f);
	Frame.A = 1.f;
	UBorder* Outer = MakePanel(Inner, Frame, FMargin(View.bHighlighted ? 5.f : 3.f));

	UWidget* Root = Outer;
	if (OnClick)
	{
		USACallbackButton* Button = Make<USACallbackButton>();
		Button->SetBackgroundColor(FLinearColor(1.f, 1.f, 1.f, 0.f));
		Button->SetContent(Outer);
		TFunction<void()> Callback = OnClick;
		Button->SetCallback([Callback]() { Callback(); });
		Root = Button;
	}
	return MakeSized(Root, 200.f, 0.f);
}

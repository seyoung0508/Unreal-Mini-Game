#include "SummonArena/UI/Screens/SABattleHUDScreen.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/UI/Widgets/SACallbackButton.h"
#include "SummonArena/UI/Widgets/SAMonsterCardWidget.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Framework/Application/SlateApplication.h"

namespace
{
	constexpr int32 GHudSlotCount = 3;
}

void USABattleHUDScreen::BindBattle(TScriptInterface<ISABattleStatus> InStatus, TScriptInterface<ISABattleCommands> InCommands)
{
	Status = InStatus;
	Commands = InCommands;
	EnsureBuilt();
	const ISABattleStatus* BattleStatus = Status.GetInterface();
	BuildCostSegments(BattleStatus ? FMath::Clamp(FMath::RoundToInt(BattleStatus->GetMaxCost()), 1, 20) : 10);
	Refresh();
}

void USABattleHUDScreen::BuildCanvas(UCanvasPanel* Canvas)
{
	// ---- 상단 중앙 ----
	InfoText = MakeText(TEXT(""), 24);
	Place(Canvas, MakePanel(InfoText, PanelColor(), FMargin(22.f, 8.f)), FAnchors(0.5f, 0.f), FVector2D(0.5f, 0.f), FVector2D(0.f, 16.f));

	// ---- 좌상단: 지휘관 ----
	UVerticalBox* CommanderBox = MakeVBox();
	AddToVBox(CommanderBox, MakeText(SAText::Get(TEXT("hud.commander"), TEXT("COMMANDER")), 18, GemColor()));
	CommanderBar = MakeBar(FLinearColor(0.3f, 0.85f, 1.f));
	AddToVBox(CommanderBox, MakeSized(CommanderBar, 320.f, 18.f));
	BonusText = MakeText(TEXT(""), 16, FLinearColor(0.9f, 0.5f, 1.f));
	AddToVBox(CommanderBox, BonusText);
	Place(Canvas, MakePanel(CommanderBox, PanelColor(), FMargin(14.f)), FAnchors(0.f, 0.f), FVector2D(0.f, 0.f), FVector2D(24.f, 16.f));

	// ---- 하단: 스킬 카드 3장 + 코스트 게이지 ----
	UVerticalBox* Bottom = MakeVBox();
	UHorizontalBox* Cards = MakeHBox();
	for (int32 Index = 0; Index < GHudSlotCount; ++Index)
	{
		FSlotWidgets Widgets;

		// 아이콘: 속성색 사각형 + 키 번호
		Widgets.IconText = MakeText(FString::FromInt(Index + 1), 26);
		Widgets.IconText->SetJustification(ETextJustify::Center);
		Widgets.Icon = MakePanel(Widgets.IconText, FLinearColor(0.2f, 0.2f, 0.25f), FMargin(4.f));
		Widgets.Icon->SetHorizontalAlignment(HAlign_Center);
		Widgets.Icon->SetVerticalAlignment(VAlign_Center);

		UVerticalBox* Text = MakeVBox();
		Widgets.Name = MakeText(TEXT(""), 16);
		Widgets.Health = MakeBar(FLinearColor(0.2f, 0.9f, 0.35f));
		Widgets.Skill = MakeText(TEXT(""), 14, Gold());
		Widgets.Cost = MakeText(TEXT(""), 14, GemColor());
		AddToVBox(Text, Widgets.Name, FMargin(0.f, 1.f));
		AddToVBox(Text, MakeSized(Widgets.Health, 170.f, 9.f), FMargin(0.f, 2.f));
		AddToVBox(Text, Widgets.Skill, FMargin(0.f, 1.f));
		AddToVBox(Text, Widgets.Cost, FMargin(0.f, 1.f));

		UHorizontalBox* Row = MakeHBox();
		AddToHBox(Row, MakeSized(Widgets.Icon, 64.f, 64.f), FMargin(0.f, 0.f, 8.f, 0.f));
		AddToHBox(Row, Text, FMargin(0.f));

		Widgets.Button = Make<USACallbackButton>();
		Widgets.Button->SetContent(Row);
		Widgets.Button->SetCallback([this, Index]() { OnSlotClicked(Index); });
		AddToHBox(Cards, MakeSized(Widgets.Button, 280.f, 96.f), FMargin(5.f, 0.f));
		Slots.Add(Widgets);
	}
	AddToVBox(Bottom, Cards);

	UHorizontalBox* CostLine = MakeHBox();
	CostText = MakeText(TEXT(""), 20, GemColor());
	AddToHBox(CostLine, MakeSized(CostText, 170.f, 0.f));
	CostRow = MakeHBox();
	AddToHBox(CostLine, MakeSized(CostRow, 680.f, 22.f));
	AddToVBox(Bottom, CostLine, FMargin(6.f, 10.f, 6.f, 0.f));
	Place(Canvas, MakePanel(Bottom, PanelColor(), FMargin(12.f)), FAnchors(0.5f, 1.f), FVector2D(0.5f, 1.f), FVector2D(0.f, -16.f));

	// ---- 우상단: 조작법 ----
	UTextBlock* Help = MakeText(SAText::Get(TEXT("hud.help"), TEXT("WASD  Move\nSPACE / LMB  Shoot (auto aim)\n1 / 2 / 3  EX Skill (uses COST)\nWalk over items to pick up")), 14, SoftGray());
	Place(Canvas, MakePanel(Help, PanelColor(), FMargin(12.f)), FAnchors(1.f, 0.f), FVector2D(1.f, 0.f), FVector2D(-20.f, 16.f));
}

void USABattleHUDScreen::BuildCostSegments(int32 SegmentCount)
{
	if (!CostRow)
	{
		return;
	}
	CostRow->ClearChildren();
	CostSegments.Reset();
	for (int32 Index = 0; Index < SegmentCount; ++Index)
	{
		UBorder* Segment = MakePanel(nullptr, FLinearColor(0.08f, 0.1f, 0.18f), FMargin(0.f));
		if (UHorizontalBoxSlot* SegmentSlot = CostRow->AddChildToHorizontalBox(Segment))
		{
			SegmentSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
			SegmentSlot->SetPadding(FMargin(2.f, 0.f));
		}
		CostSegments.Add(Segment);
	}
}

void USABattleHUDScreen::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	Refresh();
}

void USABattleHUDScreen::Refresh()
{
	const ISABattleStatus* BattleStatus = Status.GetInterface();
	if (!BattleStatus || !InfoText)
	{
		return;
	}

	SetLabel(InfoText, SAText::Format(TEXT("hud.info"), TEXT("STAGE {0}      WAVE {1} / {2}      ENEMIES {3}"),
		{ BattleStatus->GetStage(), BattleStatus->GetCurrentWave(), BattleStatus->GetTotalWaves(), BattleStatus->GetEnemiesRemaining() }));
	CommanderBar->SetPercent(BattleStatus->GetCommanderHealthPercent());
	SetLabel(BonusText, SAText::Format(TEXT("hud.bonus"), TEXT("Bonus gems  +{0}"), { BattleStatus->GetBonusGems() }));

	// 코스트: 칸 단위로 채우고, 차는 중인 칸은 어둡게
	const float Cost = BattleStatus->GetCurrentCost();
	const float MaxCost = FMath::Max(1.f, BattleStatus->GetMaxCost());
	SetLabel(CostText, SAText::Format(TEXT("hud.cost"), TEXT("COST  {0} / {1}"), { FString::Printf(TEXT("%.1f"), Cost), FString::Printf(TEXT("%.0f"), MaxCost) }));
	const float PerSegment = MaxCost / FMath::Max(1, CostSegments.Num());
	for (int32 Index = 0; Index < CostSegments.Num(); ++Index)
	{
		const float Fill = FMath::Clamp((Cost - Index * PerSegment) / PerSegment, 0.f, 1.f);
		const FLinearColor Color = Fill >= 1.f
			? FLinearColor(0.25f, 0.6f, 1.f)
			: FMath::Lerp(FLinearColor(0.08f, 0.1f, 0.18f), FLinearColor(0.15f, 0.3f, 0.55f), Fill);
		CostSegments[Index]->SetBrushColor(Color);
	}

	// 스킬 카드
	TArray<FSATeamSlotView> Views;
	BattleStatus->GetTeamSlots(Views);
	for (int32 Index = 0; Index < Slots.Num(); ++Index)
	{
		const FSlotWidgets& Widgets = Slots[Index];
		if (!Views.IsValidIndex(Index))
		{
			Widgets.Button->SetVisibility(ESlateVisibility::Hidden);
			continue;
		}
		const FSATeamSlotView& View = Views[Index];
		Widgets.Button->SetVisibility(ESlateVisibility::Visible);

		SetLabel(Widgets.Name, SAText::Format(TEXT("hud.slot_name"), TEXT("{0}  Lv.{1}"), { View.Name, View.Level }) + (View.bAlive ? FString() : SAText::Get(TEXT("hud.ko"), TEXT("  KO"))));
		SetTextColor(Widgets.Name, View.bAlive ? SAStyle::RarityColor(View.Rarity) : FLinearColor(0.5f, 0.5f, 0.5f));
		Widgets.Health->SetPercent(View.HealthPercent);
		SetLabel(Widgets.Skill, SAText::Format(TEXT("hud.slot_skill"), TEXT("EX  {0}"), { View.SkillName }));
		SetLabel(Widgets.Cost, SAText::Format(TEXT("hud.slot_cost"), TEXT("COST {0}   [{1}]"), { FString::Printf(TEXT("%.0f"), View.SkillCost), Index + 1 }));
		SetTextColor(Widgets.Cost, View.bSkillAffordable ? GemColor() : FLinearColor(0.5f, 0.5f, 0.55f));

		const FLinearColor ElementColor = SAStyle::ElementColor(View.Element);
		Widgets.Icon->SetBrushColor(View.bAlive ? (View.bSkillAffordable ? ElementColor : ElementColor * 0.35f) : FLinearColor(0.15f, 0.15f, 0.15f));
		Widgets.Button->SetBackgroundColor(View.bSkillAffordable ? ElementColor * 0.55f : FLinearColor(0.1f, 0.1f, 0.14f));
	}
}

void USABattleHUDScreen::OnSlotClicked(int32 SlotIndex)
{
	if (ISABattleCommands* BattleCommands = Commands.GetInterface())
	{
		BattleCommands->TryActivateTeamSkill(SlotIndex);
	}
	// 버튼이 키보드 포커스를 가져가 WASD 가 막히지 않도록 게임 뷰포트로 포커스 복귀
	FSlateApplication::Get().SetAllUserFocusToGameViewport();
}

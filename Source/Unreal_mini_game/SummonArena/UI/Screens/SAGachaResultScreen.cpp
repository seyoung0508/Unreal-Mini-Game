#include "SummonArena/UI/Screens/SAGachaResultScreen.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/UI/Widgets/SACallbackButton.h"
#include "SummonArena/UI/Widgets/SAMonsterCardWidget.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "Components/CanvasPanel.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Components/VerticalBox.h"

void USAGachaResultScreen::BuildCanvas(UCanvasPanel* Canvas)
{
	UVerticalBox* Header = MakeVBox();
	UTextBlock* Title = MakeText(SAText::Get(TEXT("gacha.title"), TEXT("SUMMON RESULT")), 40, Gold());
	Title->SetJustification(ETextJustify::Center);
	AddToVBox(Header, Title);
	SummaryText = MakeText(TEXT(""), 18, SoftGray());
	SummaryText->SetJustification(ETextJustify::Center);
	AddToVBox(Header, SummaryText);
	Place(Canvas, Header, FAnchors(0.5f, 0.f), FVector2D(0.5f, 0.f), FVector2D(0.f, 30.f));

	Grid = Make<UUniformGridPanel>();
	Grid->SetSlotPadding(FMargin(6.f));
	Place(Canvas, Grid, FAnchors(0.5f, 0.5f), FVector2D(0.5f, 0.5f), FVector2D(0.f, 10.f));

	USACallbackButton* Ok = MakeButton(SAText::Get(TEXT("common.ok"), TEXT("OK")), [this]()
	{
		if (ISAGameFlow* Flow = GetFlow()) { Flow->RequestReturnToLobby(); }
	}, FLinearColor(0.1f, 0.4f, 0.8f), 26);
	Place(Canvas, MakeSized(Ok, 280.f, 64.f), FAnchors(0.5f, 1.f), FVector2D(0.5f, 1.f), FVector2D(0.f, -36.f));
}

void USAGachaResultScreen::SetResults(const TArray<FSAGachaResult>& InResults)
{
	Results = InResults;
	bCardsBuilt = false;
	EnsureBuilt();
	Refresh();
}

void USAGachaResultScreen::Refresh()
{
	const USAMonsterCatalog* Monsters = GetContext().Monsters;
	if (!Grid || !Monsters || bCardsBuilt || Results.Num() == 0)
	{
		return;
	}
	bCardsBuilt = true;
	Grid->ClearChildren();

	int32 NewCount = 0;
	ESARarity Best = ESARarity::R;
	constexpr int32 Columns = 5;
	for (int32 Index = 0; Index < Results.Num(); ++Index)
	{
		const FSAGachaResult& Result = Results[Index];
		const FSAMonsterDefinition* Def = Monsters->FindMonster(Result.Id);

		FSAMonsterCardView View;
		View.Name = Def ? Def->Name : Result.Id.ToString();
		View.Rarity = Result.Rarity;
		View.Element = Def ? Def->Element : ESAElement::Fire;
		View.Role = Def ? Def->Role : ESARole::Striker;
		View.Level = Result.LevelAfter;
		View.Badge = Result.bIsNew ? SAText::Get(TEXT("gacha.new"), TEXT("NEW!")) : SAText::Format(TEXT("gacha.level_up"), TEXT("Lv.UP -> {0}"), { Result.LevelAfter });
		View.BadgeColor = Result.bIsNew ? Gold() : FLinearColor(0.6f, 1.f, 0.7f);
		View.Footer = Result.bGuaranteed ? SAText::Get(TEXT("gacha.guaranteed"), TEXT("GUARANTEED")) : FString();

		USAMonsterCardWidget* Card = CreateWidget<USAMonsterCardWidget>(this, USAMonsterCardWidget::StaticClass());
		Card->SetCard(View);
		Grid->AddChildToUniformGrid(Card, Index / Columns, Index % Columns);

		NewCount += Result.bIsNew ? 1 : 0;
		Best = Result.Rarity > Best ? Result.Rarity : Best;
	}
	SetLabel(SummaryText, SAText::Format(TEXT("gacha.summary"), TEXT("{0} summoned   |   {1} new   |   best: {2}"),
		{ Results.Num(), NewCount, SAText::Rarity(Best) }));
}

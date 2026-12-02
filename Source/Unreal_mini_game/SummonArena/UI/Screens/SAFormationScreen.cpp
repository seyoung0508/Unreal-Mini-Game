#include "SummonArena/UI/Screens/SAFormationScreen.h"
#include "SummonArena/UI/Widgets/SACallbackButton.h"
#include "SummonArena/UI/Widgets/SAMonsterCardWidget.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Data/SASkillCatalog.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/HorizontalBox.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Components/VerticalBox.h"

void USAFormationScreen::BuildCanvas(UCanvasPanel* Canvas)
{
	UVerticalBox* Layout = MakeVBox();

	UTextBlock* Title = MakeText(TEXT("TEAM FORMATION"), 38, Gold());
	Title->SetJustification(ETextJustify::Center);
	AddToVBox(Layout, Title);
	UTextBlock* Help = MakeText(TEXT("Click a monster to add or remove it.  Slot order = skill key 1 / 2 / 3."), 17, SoftGray());
	Help->SetJustification(ETextJustify::Center);
	AddToVBox(Layout, Help);

	SquadRow = MakeHBox();
	AddToVBox(Layout, MakePanel(SquadRow, PanelColor(), FMargin(10.f)), FMargin(0.f, 10.f));

	UTextBlock* RosterTitle = MakeText(TEXT("OWNED MONSTERS"), 20, GemColor());
	AddToVBox(Layout, RosterTitle, FMargin(4.f, 6.f));

	RosterGrid = Make<UUniformGridPanel>();
	RosterGrid->SetSlotPadding(FMargin(5.f));
	UScrollBox* Scroll = Make<UScrollBox>();
	Scroll->AddChild(RosterGrid);
	AddToVBox(Layout, MakeSized(MakePanel(Scroll, PanelColor(), FMargin(8.f)), 1140.f, 430.f));

	MessageText = MakeText(TEXT(""), 18, FLinearColor(1.f, 0.5f, 0.4f));
	MessageText->SetJustification(ETextJustify::Center);
	AddToVBox(Layout, MessageText);

	Place(Canvas, Layout, FAnchors(0.5f, 0.f), FVector2D(0.5f, 0.f), FVector2D(0.f, 24.f));

	USACallbackButton* Done = MakeButton(TEXT("DONE"), [this]()
	{
		if (ISAGameFlow* Flow = GetFlow()) { Flow->RequestReturnToLobby(); }
	}, FLinearColor(0.1f, 0.4f, 0.8f), 24);
	Place(Canvas, MakeSized(Done, 260.f, 60.f), FAnchors(0.5f, 1.f), FVector2D(0.5f, 1.f), FVector2D(0.f, -24.f));
}

void USAFormationScreen::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (bDirty)
	{
		bDirty = false;
		Refresh();
	}
}

void USAFormationScreen::ToggleMember(FName Id)
{
	ISAFormationEditor* Editor = GetContext().Formation.GetInterface();
	if (!Editor)
	{
		return;
	}
	const bool bChanged = Editor->ToggleFormationMember(Id);
	SetLabel(MessageText, bChanged ? FString() : FString::Printf(TEXT("Team is full (%d). Remove a member first."), Editor->GetMaxFormationSize()));
	bDirty = true;
}

UWidget* USAFormationScreen::MakeSquadSlot(int32 SlotIndex, const FSAOwnedMonster* Owned)
{
	const USAMonsterCatalog* Monsters = GetContext().Monsters;
	const FSAMonsterDefinition* Def = (Owned && Monsters) ? Monsters->FindMonster(Owned->Id) : nullptr;

	UVerticalBox* Content = MakeVBox();
	UTextBlock* KeyText = MakeText(FString::Printf(TEXT("SLOT %d   [key %d]"), SlotIndex + 1, SlotIndex + 1), 15, SoftGray());
	AddToVBox(Content, KeyText);
	if (Def)
	{
		AddToVBox(Content, MakeText(FString::Printf(TEXT("%s  %s"), *SAStyle::RarityLabel(Def->Rarity), *Def->Name), 20, SAStyle::RarityColor(Def->Rarity)));
		AddToVBox(Content, MakeText(FString::Printf(TEXT("Lv.%d  %s  (click to remove)"), Owned->Level, *SAStyle::ElementLabel(Def->Element)), 14, SAStyle::ElementColor(Def->Element)));
	}
	else
	{
		AddToVBox(Content, MakeText(TEXT("- EMPTY -"), 20, FLinearColor(0.45f, 0.45f, 0.5f)));
	}

	const FLinearColor Background = Def ? SAStyle::ElementColor(Def->Element) * 0.35f : FLinearColor(0.06f, 0.06f, 0.09f);
	USACallbackButton* Button = Make<USACallbackButton>();
	Button->SetBackgroundColor(Background);
	Button->SetContent(Content);
	if (Owned)
	{
		const FName Id = Owned->Id;
		Button->SetCallback([this, Id]() { ToggleMember(Id); });
	}
	return MakeSized(Button, 360.f, 90.f);
}

void USAFormationScreen::Refresh()
{
	const ISAProfileReader* Profile = GetContext().Profile.GetInterface();
	const ISAFormationEditor* Editor = GetContext().Formation.GetInterface();
	const USAMonsterCatalog* Monsters = GetContext().Monsters;
	const USASkillCatalog* Skills = GetContext().Skills;
	if (!Profile || !Editor || !Monsters || !SquadRow)
	{
		return;
	}

	TArray<FSAOwnedMonster> Owned;
	Profile->GetOwnedMonsters(Owned);
	TArray<FName> Team;
	Profile->GetFormationIds(Team);

	// ---- 스쿼드 슬롯 ----
	SquadRow->ClearChildren();
	for (int32 SlotIndex = 0; SlotIndex < Editor->GetMaxFormationSize(); ++SlotIndex)
	{
		const FSAOwnedMonster* Entry = Team.IsValidIndex(SlotIndex)
			? Owned.FindByPredicate([&](const FSAOwnedMonster& M) { return M.Id == Team[SlotIndex]; })
			: nullptr;
		AddToHBox(SquadRow, MakeSquadSlot(SlotIndex, Entry), FMargin(5.f, 0.f));
	}

	// ---- 보유 목록: 등급 > 레벨 순 ----
	Owned.Sort([Monsters](const FSAOwnedMonster& A, const FSAOwnedMonster& B)
	{
		const FSAMonsterDefinition* DA = Monsters->FindMonster(A.Id);
		const FSAMonsterDefinition* DB = Monsters->FindMonster(B.Id);
		const int32 RA = DA ? static_cast<int32>(DA->Rarity) : -1;
		const int32 RB = DB ? static_cast<int32>(DB->Rarity) : -1;
		return RA != RB ? RA > RB : A.Level > B.Level;
	});

	RosterGrid->ClearChildren();
	constexpr int32 Columns = 5;
	int32 CardIndex = 0;
	for (const FSAOwnedMonster& Monster : Owned)
	{
		const FSAMonsterDefinition* Def = Monsters->FindMonster(Monster.Id);
		if (!Def)
		{
			continue;
		}
		const int32 SlotIndex = Team.IndexOfByKey(Monster.Id);
		const FSASkillDefinition* Skill = Skills ? Skills->FindSkill(Def->SkillId) : nullptr;

		FSAMonsterCardView View;
		View.Name = Def->Name;
		View.Rarity = Def->Rarity;
		View.Element = Def->Element;
		View.Role = Def->Role;
		View.Level = Monster.Level;
		View.bHighlighted = SlotIndex != INDEX_NONE;
		View.Badge = View.bHighlighted ? FString::Printf(TEXT("SLOT %d"), SlotIndex + 1) : FString();
		View.BadgeColor = Gold();
		View.Footer = Skill ? FString::Printf(TEXT("EX %s (cost %.0f)"), *Skill->Name, Skill->Cost) : FString();

		const FName Id = Monster.Id;
		USAMonsterCardWidget* Card = CreateWidget<USAMonsterCardWidget>(this, USAMonsterCardWidget::StaticClass());
		Card->SetCard(View, [this, Id]() { ToggleMember(Id); });
		RosterGrid->AddChildToUniformGrid(Card, CardIndex / Columns, CardIndex % Columns);
		++CardIndex;
	}
}

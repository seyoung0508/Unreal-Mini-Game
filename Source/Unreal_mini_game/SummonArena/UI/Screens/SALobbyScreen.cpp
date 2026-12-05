#include "SummonArena/UI/Screens/SALobbyScreen.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/UI/Widgets/SACallbackButton.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "Components/CanvasPanel.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

void USALobbyScreen::BuildCanvas(UCanvasPanel* Canvas)
{
	// ---- 좌상단: 타이틀 + 플레이어 정보 ----
	UVerticalBox* Info = MakeVBox();
	AddToVBox(Info, MakeText(SAText::Get(TEXT("lobby.title"), TEXT("SUMMON ARENA")), 46, Gold()));
	AddToVBox(Info, MakeText(SAText::Get(TEXT("lobby.subtitle"), TEXT("Gacha Summon  x  3D Arena Battle")), 18, SoftGray()));
	GemsText = MakeText(TEXT(""), 32, GemColor());
	AddToVBox(Info, GemsText, FMargin(0.f, 18.f, 0.f, 4.f));
	StageText = MakeText(TEXT(""), 22);
	AddToVBox(Info, StageText);
	PityText = MakeText(TEXT(""), 20, FLinearColor(0.9f, 0.6f, 1.f));
	AddToVBox(Info, PityText);
	CollectionText = MakeText(TEXT(""), 20);
	AddToVBox(Info, CollectionText);
	TeamText = MakeText(TEXT(""), 17, SoftGray());
	TeamText->SetAutoWrapText(true);
	AddToVBox(Info, MakeSized(TeamText, 430.f, 0.f), FMargin(0.f, 10.f, 0.f, 0.f));
	Place(Canvas, MakePanel(Info, PanelColor(), FMargin(26.f)), FAnchors(0.f, 0.f), FVector2D(0.f, 0.f), FVector2D(40.f, 40.f));

	// ---- 우측: 메뉴 ----
	UVerticalBox* Menu = MakeVBox();
	auto AddMenuButton = [this, Menu](TFunction<void()> OnClick, const FLinearColor& Color) -> UTextBlock*
	{
		USACallbackButton* Button = MakeButton(TEXT(""), MoveTemp(OnClick), Color, 24);
		AddToVBox(Menu, MakeSized(Button, 400.f, 70.f), FMargin(0.f, 6.f));
		return Cast<UTextBlock>(Button->GetContent());
	};
	PullOneLabel = AddMenuButton([this]() { OnPullClicked(1); }, FLinearColor(0.35f, 0.15f, 0.65f));
	PullTenLabel = AddMenuButton([this]() { OnPullClicked(10); }, FLinearColor(0.6f, 0.2f, 0.75f));
	SetLabel(AddMenuButton([this]()
	{
		if (ISAGameFlow* Flow = GetFlow()) { Flow->RequestOpenFormation(); }
	}, FLinearColor(0.1f, 0.35f, 0.7f)), SAText::Get(TEXT("lobby.formation"), TEXT("TEAM FORMATION")));
	BattleLabel = AddMenuButton([this]()
	{
		if (ISAGameFlow* Flow = GetFlow()) { Flow->RequestStartBattle(); }
	}, FLinearColor(0.75f, 0.25f, 0.1f));
	SetLabel(AddMenuButton([this]() { OnResetClicked(); }, FLinearColor(0.25f, 0.25f, 0.3f)), SAText::Get(TEXT("lobby.reset"), TEXT("RESET SAVE")));
	SetLabel(AddMenuButton([this]()
	{
		if (ISAGameFlow* Flow = GetFlow()) { Flow->RequestQuit(); }
	}, FLinearColor(0.15f, 0.15f, 0.18f)), SAText::Get(TEXT("lobby.quit"), TEXT("QUIT")));
	Place(Canvas, MakePanel(Menu, PanelColor(), FMargin(20.f)), FAnchors(1.f, 0.5f), FVector2D(1.f, 0.5f), FVector2D(-40.f, 0.f));

	// ---- 하단: 확률 공지 + 메시지 ----
	UVerticalBox* Bottom = MakeVBox();
	RatesText = MakeText(TEXT(""), 16, SoftGray());
	RatesText->SetJustification(ETextJustify::Center);
	AddToVBox(Bottom, RatesText);
	MessageText = MakeText(SAText::Get(TEXT("lobby.welcome"), TEXT("Summon monsters, build a team of 3, and clear the waves!")), 20);
	MessageText->SetJustification(ETextJustify::Center);
	AddToVBox(Bottom, MessageText);
	Place(Canvas, MakePanel(Bottom, PanelColor(), FMargin(18.f, 10.f)), FAnchors(0.5f, 1.f), FVector2D(0.5f, 1.f), FVector2D(0.f, -30.f));
}

void USALobbyScreen::Refresh()
{
	const ISAProfileReader* Profile = GetContext().Profile.GetInterface();
	const ISAGachaInfo* Gacha = GetContext().Gacha.GetInterface();
	const USAMonsterCatalog* Monsters = GetContext().Monsters;
	if (!Profile || !Gacha || !GemsText)
	{
		return;
	}

	TArray<FSAOwnedMonster> Owned;
	Profile->GetOwnedMonsters(Owned);
	TArray<FName> Team;
	Profile->GetFormationIds(Team);

	SetLabel(GemsText, SAText::Format(TEXT("lobby.gems"), TEXT("GEMS  {0}"), { Profile->GetGems() }));
	SetLabel(StageText, SAText::Format(TEXT("lobby.stage"), TEXT("Next Stage  {0}"), { Profile->GetCurrentStage() }));
	SetLabel(PityText, SAText::Format(TEXT("lobby.pity"), TEXT("SSR Pity  {0} / {1}"), { Profile->GetPullsSinceSSR(), Gacha->GetHardPity() }));
	SetLabel(CollectionText, SAText::Format(TEXT("lobby.collection"), TEXT("Collection  {0} / {1}"), { Owned.Num(), Monsters ? Monsters->GetAllMonsters().Num() : 0 }));

	FString TeamLine = SAText::Get(TEXT("lobby.team"), TEXT("Team: "));
	for (int32 Index = 0; Index < Team.Num(); ++Index)
	{
		const FSAMonsterDefinition* Def = Monsters ? Monsters->FindMonster(Team[Index]) : nullptr;
		const FSAOwnedMonster* Entry = Owned.FindByPredicate([&](const FSAOwnedMonster& M) { return M.Id == Team[Index]; });
		TeamLine += FString::Printf(TEXT("%s[%d] %s Lv.%d"), Index > 0 ? TEXT("  ") : TEXT(""), Index + 1,
			Def ? *Def->Name : TEXT("?"), Entry ? Entry->Level : 1);
	}
	if (Team.Num() == 0)
	{
		TeamLine += SAText::Get(TEXT("lobby.team_empty"), TEXT("(empty - auto fill on battle)"));
	}
	SetLabel(TeamText, TeamLine);

	SetLabel(PullOneLabel, SAText::Format(TEXT("lobby.summon1"), TEXT("SUMMON x1   ({0})"), { Gacha->GetPullCost(1) }));
	SetLabel(PullTenLabel, SAText::Format(TEXT("lobby.summon10"), TEXT("SUMMON x10  ({0})"), { Gacha->GetPullCost(10) }));
	SetLabel(BattleLabel, SAText::Format(TEXT("lobby.start"), TEXT("START STAGE {0}"), { Profile->GetCurrentStage() }));
	SetLabel(RatesText, SAText::Format(TEXT("lobby.rates"),
		TEXT("Rates  SSR {0}%  /  SR {1}%  /  R {2}%      10x summon guarantees SR+      SSR pity at {3}"),
		{ FString::Printf(TEXT("%.1f"), Gacha->GetRarityRate(ESARarity::SSR) * 100.f),
		  FString::Printf(TEXT("%.1f"), Gacha->GetRarityRate(ESARarity::SR) * 100.f),
		  FString::Printf(TEXT("%.1f"), Gacha->GetRarityRate(ESARarity::R) * 100.f),
		  Gacha->GetHardPity() }));
}

void USALobbyScreen::OnPullClicked(int32 Count)
{
	ISAGameFlow* Flow = GetFlow();
	if (!Flow)
	{
		return;
	}
	FText Error;
	if (!Flow->RequestPull(Count, Error))
	{
		ShowMessage(Error.ToString(), FLinearColor(1.f, 0.35f, 0.3f));
	}
}

void USALobbyScreen::OnResetClicked()
{
	// 실수 방지: 두 번 눌러야 초기화
	if (!bResetArmed)
	{
		bResetArmed = true;
		ShowMessage(SAText::Get(TEXT("lobby.reset_confirm"), TEXT("Press RESET SAVE again to erase all progress.")), FLinearColor(1.f, 0.5f, 0.3f));
		return;
	}
	if (ISAGameFlow* Flow = GetFlow())
	{
		Flow->RequestResetProfile();
	}
}

void USALobbyScreen::ShowMessage(const FString& Message, const FLinearColor& Color)
{
	SetLabel(MessageText, Message);
	SetTextColor(MessageText, Color);
}

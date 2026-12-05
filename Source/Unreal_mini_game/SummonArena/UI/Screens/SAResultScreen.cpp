#include "SummonArena/UI/Screens/SAResultScreen.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/UI/Widgets/SACallbackButton.h"
#include "Components/CanvasPanel.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

void USAResultScreen::BuildCanvas(UCanvasPanel* Canvas)
{
	UVerticalBox* Box = MakeVBox();
	TitleText = MakeText(TEXT(""), 64, Gold());
	TitleText->SetJustification(ETextJustify::Center);
	AddToVBox(Box, TitleText);
	SubtitleText = MakeText(TEXT(""), 22, SoftGray());
	SubtitleText->SetJustification(ETextJustify::Center);
	AddToVBox(Box, SubtitleText, FMargin(0.f, 4.f));
	RewardText = MakeText(TEXT(""), 30, GemColor());
	RewardText->SetJustification(ETextJustify::Center);
	AddToVBox(Box, RewardText, FMargin(0.f, 16.f, 0.f, 4.f));
	TotalText = MakeText(TEXT(""), 20);
	TotalText->SetJustification(ETextJustify::Center);
	AddToVBox(Box, TotalText);

	USACallbackButton* ReturnButton = MakeButton(SAText::Get(TEXT("result.return"), TEXT("RETURN TO LOBBY")), [this]()
	{
		if (ISAGameFlow* Flow = GetFlow()) { Flow->RequestReturnToLobby(); }
	}, FLinearColor(0.1f, 0.4f, 0.8f), 24);
	AddToVBox(Box, MakeSized(ReturnButton, 360.f, 66.f), FMargin(0.f, 26.f, 0.f, 0.f));

	Place(Canvas, MakePanel(Box, PanelColor(), FMargin(52.f, 34.f)), FAnchors(0.5f, 0.5f), FVector2D(0.5f, 0.5f), FVector2D::ZeroVector);
}

void USAResultScreen::SetOutcome(bool bInVictory, int32 InReward, int32 InStage)
{
	bVictory = bInVictory;
	Reward = InReward;
	BattleStage = InStage;
	EnsureBuilt();
	Refresh();
}

void USAResultScreen::Refresh()
{
	if (!TitleText)
	{
		return;
	}
	SetLabel(TitleText, bVictory ? SAText::Get(TEXT("result.clear"), TEXT("STAGE CLEAR!")) : SAText::Get(TEXT("result.failed"), TEXT("STAGE FAILED")));
	SetTextColor(TitleText, bVictory ? Gold() : FLinearColor(1.f, 0.35f, 0.3f));
	SetLabel(SubtitleText, bVictory
		? SAText::Format(TEXT("result.clear_sub"), TEXT("Stage {0} cleared.  Next: stage {1}"), { BattleStage, BattleStage + 1 })
		: SAText::Format(TEXT("result.failed_sub"), TEXT("Summon stronger monsters and retry stage {0}"), { BattleStage }));
	SetLabel(RewardText, SAText::Format(TEXT("result.reward"), TEXT("REWARD  +{0} gems"), { Reward }));

	const ISAProfileReader* Profile = GetContext().Profile.GetInterface();
	SetLabel(TotalText, Profile ? SAText::Format(TEXT("result.total"), TEXT("Total gems  {0}"), { Profile->GetGems() }) : FString());
}

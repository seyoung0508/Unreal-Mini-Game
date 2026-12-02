#include "SummonArena/Game/SABattleDebugHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"

void ASABattleDebugHUD::DrawBar(float X, float Y, float Width, float Height, float Percent, const FLinearColor& Fill)
{
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.6f), X - 2.f, Y - 2.f, Width + 4.f, Height + 4.f);
	DrawRect(Fill, X, Y, Width * FMath::Clamp(Percent, 0.f, 1.f), Height);
}

void ASABattleDebugHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas)
	{
		return;
	}
	UFont* HudFont = GEngine ? GEngine->GetMediumFont() : nullptr;
	const float W = Canvas->ClipX;
	const float H = Canvas->ClipY;

	const ISABattleStatus* BattleStatus = Status.GetInterface();
	if (BattleStatus)
	{
		// 상단: 스테이지 / 웨이브 / 남은 적
		const FString Info = FString::Printf(TEXT("STAGE %d    WAVE %d / %d    ENEMIES %d    BONUS GEMS +%d"),
			BattleStatus->GetStage(), BattleStatus->GetCurrentWave(), BattleStatus->GetTotalWaves(),
			BattleStatus->GetEnemiesRemaining(), BattleStatus->GetBonusGems());
		DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.5f), W * 0.5f - 330.f, 14.f, 660.f, 34.f);
		DrawText(Info, FLinearColor::White, W * 0.5f - 310.f, 20.f, HudFont, 1.2f);

		// 좌상단: 지휘관 HP
		DrawText(TEXT("COMMANDER"), FLinearColor(0.55f, 0.9f, 1.f), 24.f, 20.f, HudFont, 1.1f);
		DrawBar(24.f, 46.f, 300.f, 16.f, BattleStatus->GetCommanderHealthPercent(), FLinearColor(0.3f, 0.85f, 1.f));

		// 하단: 스킬 슬롯 3개
		TArray<FSATeamSlotView> Slots;
		BattleStatus->GetTeamSlots(Slots);
		const float SlotWidth = 250.f;
		const float StartX = W * 0.5f - (SlotWidth * 3.f + 20.f) * 0.5f;
		const float SlotY = H - 170.f;
		for (int32 Index = 0; Index < Slots.Num() && Index < 3; ++Index)
		{
			const FSATeamSlotView& View = Slots[Index];
			const float X = StartX + Index * (SlotWidth + 10.f);
			const FLinearColor Background = View.bSkillAffordable ? SAStyle::ElementColor(View.Element) * 0.7f : FLinearColor(0.1f, 0.1f, 0.14f, 0.85f);
			DrawRect(Background, X, SlotY, SlotWidth, 100.f);
			DrawText(FString::Printf(TEXT("[%d] %s Lv.%d%s"), Index + 1, *View.Name, View.Level, View.bAlive ? TEXT("") : TEXT(" (KO)")),
				View.bAlive ? SAStyle::RarityColor(View.Rarity) : FLinearColor::Gray, X + 10.f, SlotY + 8.f, HudFont, 1.f);
			DrawBar(X + 10.f, SlotY + 38.f, SlotWidth - 20.f, 10.f, View.HealthPercent, FLinearColor(0.2f, 0.9f, 0.35f));
			DrawText(FString::Printf(TEXT("EX %s  COST %.0f"), *View.SkillName, View.SkillCost), FLinearColor(1.f, 0.82f, 0.3f), X + 10.f, SlotY + 60.f, HudFont, 1.f);
		}

		// 코스트 게이지
		const float MaxCost = FMath::Max(1.f, BattleStatus->GetMaxCost());
		const float CostY = H - 56.f;
		DrawText(FString::Printf(TEXT("COST %.1f / %.0f"), BattleStatus->GetCurrentCost(), MaxCost), FLinearColor(0.55f, 0.8f, 1.f), StartX, CostY - 4.f, HudFont, 1.1f);
		DrawBar(StartX + 170.f, CostY, SlotWidth * 3.f + 20.f - 170.f, 20.f, BattleStatus->GetCurrentCost() / MaxCost, FLinearColor(0.2f, 0.55f, 1.f));
	}

	// 우하단: 조작법
	DrawText(TEXT("WASD Move   SPACE/LMB Shoot (auto aim)   1/2/3 EX Skill   Walk over items"), FLinearColor(0.7f, 0.74f, 0.82f), 24.f, H - 30.f, HudFont, 1.f);

	if (!Message.IsEmpty())
	{
		DrawText(Message, MessageColor, W * 0.5f - 200.f, H * 0.35f, HudFont, 2.f);
	}
}

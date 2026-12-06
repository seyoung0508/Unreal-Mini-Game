#pragma once

#include "CoreMinimal.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SABattleHUDScreen.generated.h"

class UTextBlock;
class UProgressBar;
class UBorder;
class UHorizontalBox;
class USACallbackButton;

UCLASS()
class UNREAL_MINI_GAME_API USABattleHUDScreen : public USAWidgetBase
{
	GENERATED_BODY()

public:
	void BindBattle(TScriptInterface<ISABattleStatus> InStatus, TScriptInterface<ISABattleCommands> InCommands);

protected:
	virtual void BuildCanvas(UCanvasPanel* Canvas) override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void Refresh() override;

private:
	struct FSlotWidgets
	{
		USACallbackButton* Button = nullptr;
		UBorder* Icon = nullptr;
		UTextBlock* IconText = nullptr;
		UTextBlock* Name = nullptr;
		UProgressBar* Health = nullptr;
		UTextBlock* Skill = nullptr;
		UTextBlock* Cost = nullptr;
	};

	void BuildCostSegments(int32 SegmentCount);
	void OnSlotClicked(int32 SlotIndex);

	UPROPERTY() TScriptInterface<ISABattleStatus> Status;
	UPROPERTY() TScriptInterface<ISABattleCommands> Commands;

	UPROPERTY() TObjectPtr<UTextBlock> InfoText;
	UPROPERTY() TObjectPtr<UTextBlock> BonusText;
	UPROPERTY() TObjectPtr<UProgressBar> CommanderBar;
	UPROPERTY() TObjectPtr<UTextBlock> CostText;
	UPROPERTY() TObjectPtr<UHorizontalBox> CostRow;
	UPROPERTY() TArray<TObjectPtr<UBorder>> CostSegments;

	TArray<FSlotWidgets> Slots;
};

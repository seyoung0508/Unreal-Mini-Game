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

/**
 * 전투 HUD
 *  - 상단: 스테이지 / 웨이브 / 남은 적 / 보너스 젬
 *  - 좌상단: 지휘관 체력바
 *  - 하단: 1·2·3 스킬 카드 (아이콘, 이름, 아군 체력바, 스킬명, 코스트) + 세그먼트 코스트 게이지
 * 전투 구현을 모르고 ISABattleStatus(읽기) / ISABattleCommands(명령) 만 사용한다 (DIP, ISP).
 * (몬스터 머리 위 체력바와 데미지 팝업은 월드 공간 컴포넌트가 담당)
 */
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

	/** 위젯 트리가 소유하는 위젯들의 바로가기 (수명은 트리가 관리) */
	TArray<FSlotWidgets> Slots;
};

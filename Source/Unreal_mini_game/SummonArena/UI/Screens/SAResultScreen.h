#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAResultScreen.generated.h"

class UTextBlock;

/** 전투 결과: 클리어/실패, 보상 젬, 보유 젬, 다음 스테이지, 로비 복귀 */
UCLASS()
class UNREAL_MINI_GAME_API USAResultScreen : public USAWidgetBase
{
	GENERATED_BODY()

public:
	void SetOutcome(bool bInVictory, int32 InReward, int32 InStage);

protected:
	virtual void BuildCanvas(UCanvasPanel* Canvas) override;
	virtual void Refresh() override;

private:
	UPROPERTY() TObjectPtr<UTextBlock> TitleText;
	UPROPERTY() TObjectPtr<UTextBlock> SubtitleText;
	UPROPERTY() TObjectPtr<UTextBlock> RewardText;
	UPROPERTY() TObjectPtr<UTextBlock> TotalText;

	bool bVictory = false;
	int32 Reward = 0;
	int32 BattleStage = 1;
};

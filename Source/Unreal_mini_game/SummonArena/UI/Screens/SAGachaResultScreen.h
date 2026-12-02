#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAGachaResultScreen.generated.h"

class UUniformGridPanel;
class UTextBlock;

/** 소환 결과: 등급색 카드 그리드 (NEW! / Lv.UP / GUARANTEED) */
UCLASS()
class UNREAL_MINI_GAME_API USAGachaResultScreen : public USAWidgetBase
{
	GENERATED_BODY()

public:
	void SetResults(const TArray<FSAGachaResult>& InResults);

protected:
	virtual void BuildCanvas(UCanvasPanel* Canvas) override;
	virtual void Refresh() override;

private:
	UPROPERTY() TObjectPtr<UUniformGridPanel> Grid;
	UPROPERTY() TObjectPtr<UTextBlock> SummaryText;
	TArray<FSAGachaResult> Results;
	bool bCardsBuilt = false;
};

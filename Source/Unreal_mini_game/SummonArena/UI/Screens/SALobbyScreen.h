#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SALobbyScreen.generated.h"

class UTextBlock;

/** 로비: 보유 젬/스테이지/천장 표시 + 소환 x1 / x10, 편성, 출격, 세이브 초기화, 종료 */
UCLASS()
class UNREAL_MINI_GAME_API USALobbyScreen : public USAWidgetBase
{
	GENERATED_BODY()

public:
	void ShowMessage(const FString& Message, const FLinearColor& Color);

protected:
	virtual void BuildCanvas(UCanvasPanel* Canvas) override;
	virtual void Refresh() override;

private:
	void OnPullClicked(int32 Count);
	void OnResetClicked();

	UPROPERTY() TObjectPtr<UTextBlock> GemsText;
	UPROPERTY() TObjectPtr<UTextBlock> StageText;
	UPROPERTY() TObjectPtr<UTextBlock> PityText;
	UPROPERTY() TObjectPtr<UTextBlock> CollectionText;
	UPROPERTY() TObjectPtr<UTextBlock> TeamText;
	UPROPERTY() TObjectPtr<UTextBlock> RatesText;
	UPROPERTY() TObjectPtr<UTextBlock> MessageText;
	UPROPERTY() TObjectPtr<UTextBlock> PullOneLabel;
	UPROPERTY() TObjectPtr<UTextBlock> PullTenLabel;
	UPROPERTY() TObjectPtr<UTextBlock> BattleLabel;

	bool bResetArmed = false;
};

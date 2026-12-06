#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SALobbyScreen.generated.h"

class UTextBlock;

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

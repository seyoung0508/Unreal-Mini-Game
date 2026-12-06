#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAFormationScreen.generated.h"

class UUniformGridPanel;
class UHorizontalBox;
class UTextBlock;
class UScrollBox;

UCLASS()
class UNREAL_MINI_GAME_API USAFormationScreen : public USAWidgetBase
{
	GENERATED_BODY()

protected:
	virtual void BuildCanvas(UCanvasPanel* Canvas) override;
	virtual void Refresh() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	void ToggleMember(FName Id);
	UWidget* MakeSquadSlot(int32 SlotIndex, const FSAOwnedMonster* Owned);

	UPROPERTY() TObjectPtr<UHorizontalBox> SquadRow;
	UPROPERTY() TObjectPtr<UUniformGridPanel> RosterGrid;
	UPROPERTY() TObjectPtr<UTextBlock> MessageText;

	bool bDirty = false;
};

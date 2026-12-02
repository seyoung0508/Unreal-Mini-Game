#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAFormationScreen.generated.h"

class UUniformGridPanel;
class UHorizontalBox;
class UTextBlock;
class UScrollBox;

/** 편성: 상단 3칸 스쿼드 슬롯 + 보유 몬스터 카드 목록 (클릭으로 넣기/빼기) */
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

	/** 버튼 콜백 도중 자기 자신을 지우지 않도록 다음 틱에 다시 그린다 */
	bool bDirty = false;
};

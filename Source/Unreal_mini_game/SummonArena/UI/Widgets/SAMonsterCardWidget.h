#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAMonsterCardWidget.generated.h"

/** 카드 한 장에 표시할 내용 (뷰 모델) */
struct FSAMonsterCardView
{
	FString Name;
	ESARarity Rarity = ESARarity::R;
	ESAElement Element = ESAElement::Fire;
	ESARole Role = ESARole::Striker;
	int32 Level = 1;
	FString Badge;          // "NEW!" / "Lv.UP -> 3" / "SLOT 1" 등
	FLinearColor BadgeColor = FLinearColor::White;
	FString Footer;         // 스킬 이름 등
	bool bHighlighted = false;
};

/**
 * 재사용 몬스터 카드: 등급색 테두리 + 속성색 아이콘(역할 머리글자) + 이름/레벨/배지.
 * 가챠 결과 화면과 편성 화면이 공유한다. 클릭 콜백은 선택.
 */
UCLASS()
class UNREAL_MINI_GAME_API USAMonsterCardWidget : public USAWidgetBase
{
	GENERATED_BODY()

public:
	void SetCard(const FSAMonsterCardView& InView, TFunction<void()> InOnClick = nullptr);

	static FString RoleInitial(ESARole Role);

protected:
	virtual UWidget* BuildRoot() override;

private:
	FSAMonsterCardView View;
	TFunction<void()> OnClick;
};

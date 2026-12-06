#pragma once

#include "CoreMinimal.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SAMonsterCardWidget.generated.h"

struct FSAMonsterCardView
{
	FString Name;
	ESARarity Rarity = ESARarity::R;
	ESAElement Element = ESAElement::Fire;
	ESARole Role = ESARole::Striker;
	int32 Level = 1;
	FString Badge;
	FLinearColor BadgeColor = FLinearColor::White;
	FString Footer;
	bool bHighlighted = false;
};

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

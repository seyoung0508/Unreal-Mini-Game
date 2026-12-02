#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "SACallbackButton.generated.h"

/** 람다 콜백을 받는 버튼 (C++ 로 동적 목록/카드 UI 를 만들기 위함) */
UCLASS()
class UNREAL_MINI_GAME_API USACallbackButton : public UButton
{
	GENERATED_BODY()

public:
	void SetCallback(TFunction<void()> InCallback);

private:
	UFUNCTION()
	void HandleClicked();

	TFunction<void()> Callback;
};

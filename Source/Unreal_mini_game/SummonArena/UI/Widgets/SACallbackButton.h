#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "SACallbackButton.generated.h"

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

#include "SummonArena/UI/Widgets/SACallbackButton.h"

void USACallbackButton::SetCallback(TFunction<void()> InCallback)
{
	Callback = MoveTemp(InCallback);
	OnClicked.AddUniqueDynamic(this, &USACallbackButton::HandleClicked);
}

void USACallbackButton::HandleClicked()
{
	if (Callback)
	{
		Callback();
	}
}

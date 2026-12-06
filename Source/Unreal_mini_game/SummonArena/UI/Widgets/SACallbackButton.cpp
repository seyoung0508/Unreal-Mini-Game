#include "SummonArena/UI/Widgets/SACallbackButton.h"

void USACallbackButton::SetCallback(TFunction<void()> InCallback)
{
	Callback = MoveTemp(InCallback);
	// 버튼 클릭에 람다를 실행하도록 바인딩했습니다.
	OnClicked.AddUniqueDynamic(this, &USACallbackButton::HandleClicked);
}

void USACallbackButton::HandleClicked()
{
	if (Callback)
	{
		Callback();
	}
}

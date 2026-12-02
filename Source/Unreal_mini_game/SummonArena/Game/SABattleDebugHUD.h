#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SABattleDebugHUD.generated.h"

/**
 * 전투 확인용 경량 HUD (Canvas 직접 그리기, 위젯 에셋 없음).
 * ISABattleStatus 만 읽으므로 전투 구현과 독립적이다. 3차 개발에서 UMG 화면으로 교체 예정.
 */
UCLASS()
class UNREAL_MINI_GAME_API ASABattleDebugHUD : public AHUD
{
	GENERATED_BODY()

public:
	void SetStatusSource(TScriptInterface<ISABattleStatus> InStatus) { Status = InStatus; }
	void SetMessage(const FString& InMessage, const FLinearColor& InColor) { Message = InMessage; MessageColor = InColor; }

	virtual void DrawHUD() override;

private:
	void DrawBar(float X, float Y, float Width, float Height, float Percent, const FLinearColor& Fill);

	UPROPERTY() TScriptInterface<ISABattleStatus> Status;
	FString Message;
	FLinearColor MessageColor = FLinearColor::White;
};

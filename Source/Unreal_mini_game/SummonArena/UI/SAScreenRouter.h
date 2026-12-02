#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/UI/SAScreenContext.h"
#include "SAScreenRouter.generated.h"

class APlayerController;
class USAWidgetBase;
class USALobbyScreen;

UENUM(BlueprintType)
enum class ESAInputMode : uint8
{
	UIOnly,      // 로비/가챠/편성/결과: 마우스로 UI 조작
	GameAndUI,   // 전투: 키보드 조작 + HUD 카드 클릭
	None         // 연출 중: 화면 없음, 입력 없음
};

/**
 * 화면 전환 담당 (SRP): 현재 화면 1개를 생성/교체하고 입력 모드를 맞춘다.
 * 어떤 화면을 언제 띄울지는 GameMode(흐름)가 결정하고, 화면의 데이터는 FSAScreenContext 로 주입한다.
 */
UCLASS()
class UNREAL_MINI_GAME_API USAScreenRouter : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(APlayerController* InOwner, const FSAScreenContext& InContext);

	USALobbyScreen* ShowLobby();
	void ShowGachaResults(const TArray<FSAGachaResult>& Results);
	void ShowFormation();
	void ShowBattleHUD(TScriptInterface<ISABattleStatus> Status, TScriptInterface<ISABattleCommands> Commands);
	void ShowBattleResult(bool bVictory, int32 Reward, int32 Stage);
	void ClearScreen(ESAInputMode InputMode = ESAInputMode::None);

private:
	template <typename TScreen>
	TScreen* CreateScreen();
	void Present(USAWidgetBase* Screen, ESAInputMode InputMode);
	void ApplyInputMode(ESAInputMode InputMode);

	TWeakObjectPtr<APlayerController> Owner;
	FSAScreenContext Context;
	UPROPERTY() TObjectPtr<USAWidgetBase> CurrentScreen;
};

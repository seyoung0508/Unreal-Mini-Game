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
	UIOnly,
	GameAndUI,
	None
};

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

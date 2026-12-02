#include "SummonArena/UI/SAScreenRouter.h"
#include "SummonArena/UI/SAWidgetBase.h"
#include "SummonArena/UI/Screens/SABattleHUDScreen.h"
#include "SummonArena/UI/Screens/SAFormationScreen.h"
#include "SummonArena/UI/Screens/SAGachaResultScreen.h"
#include "SummonArena/UI/Screens/SALobbyScreen.h"
#include "SummonArena/UI/Screens/SAResultScreen.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

void USAScreenRouter::Initialize(APlayerController* InOwner, const FSAScreenContext& InContext)
{
	Owner = InOwner;
	Context = InContext;
}

template <typename TScreen>
TScreen* USAScreenRouter::CreateScreen()
{
	ClearScreen(ESAInputMode::None);
	APlayerController* PC = Owner.Get();
	if (!PC)
	{
		return nullptr;
	}
	TScreen* Screen = CreateWidget<TScreen>(PC, TScreen::StaticClass());
	if (Screen)
	{
		Screen->SetScreenContext(Context);
	}
	return Screen;
}

void USAScreenRouter::Present(USAWidgetBase* Screen, ESAInputMode InputMode)
{
	if (!Screen)
	{
		return;
	}
	Screen->AddToViewport();
	CurrentScreen = Screen;
	ApplyInputMode(InputMode);
}

void USAScreenRouter::ApplyInputMode(ESAInputMode InputMode)
{
	APlayerController* PC = Owner.Get();
	if (!PC)
	{
		return;
	}
	switch (InputMode)
	{
	case ESAInputMode::UIOnly:
	{
		FInputModeUIOnly Mode;
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(Mode);
		PC->bShowMouseCursor = true;
		break;
	}
	case ESAInputMode::GameAndUI:
	{
		FInputModeGameAndUI Mode;
		Mode.SetHideCursorDuringCapture(false);
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(Mode);
		PC->bShowMouseCursor = true;
		break;
	}
	case ESAInputMode::None:
	default:
		PC->SetInputMode(FInputModeUIOnly());
		PC->bShowMouseCursor = false;
		break;
	}
}

void USAScreenRouter::ClearScreen(ESAInputMode InputMode)
{
	if (CurrentScreen)
	{
		CurrentScreen->RemoveFromParent();
		CurrentScreen = nullptr;
	}
	ApplyInputMode(InputMode);
}

USALobbyScreen* USAScreenRouter::ShowLobby()
{
	USALobbyScreen* Screen = CreateScreen<USALobbyScreen>();
	Present(Screen, ESAInputMode::UIOnly);
	return Screen;
}

void USAScreenRouter::ShowGachaResults(const TArray<FSAGachaResult>& Results)
{
	USAGachaResultScreen* Screen = CreateScreen<USAGachaResultScreen>();
	if (Screen)
	{
		Screen->SetResults(Results);
	}
	Present(Screen, ESAInputMode::UIOnly);
}

void USAScreenRouter::ShowFormation()
{
	Present(CreateScreen<USAFormationScreen>(), ESAInputMode::UIOnly);
}

void USAScreenRouter::ShowBattleHUD(TScriptInterface<ISABattleStatus> Status, TScriptInterface<ISABattleCommands> Commands)
{
	USABattleHUDScreen* Screen = CreateScreen<USABattleHUDScreen>();
	if (Screen)
	{
		Screen->BindBattle(Status, Commands);
	}
	Present(Screen, ESAInputMode::GameAndUI);
}

void USAScreenRouter::ShowBattleResult(bool bVictory, int32 Reward, int32 Stage)
{
	USAResultScreen* Screen = CreateScreen<USAResultScreen>();
	if (Screen)
	{
		Screen->SetOutcome(bVictory, Reward, Stage);
	}
	Present(Screen, ESAInputMode::UIOnly);
}

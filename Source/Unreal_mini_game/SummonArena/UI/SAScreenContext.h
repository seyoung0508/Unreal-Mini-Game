#pragma once

#include "CoreMinimal.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/UI/SAUIInterfaces.h"

class USAMonsterCatalog;
class USASkillCatalog;

/**
 * 화면들이 사용하는 의존성 묶음. 조립 루트(GameMode)가 채워 ScreenRouter 를 통해 주입한다.
 * 위젯은 이 인터페이스들만 알고 구체 클래스는 모른다 (DIP).
 */
struct FSAScreenContext
{
	TScriptInterface<ISAGameFlow> Flow;
	TScriptInterface<ISAProfileReader> Profile;
	TScriptInterface<ISAFormationEditor> Formation;
	TScriptInterface<ISAGachaInfo> Gacha;
	const USAMonsterCatalog* Monsters = nullptr;
	const USASkillCatalog* Skills = nullptr;

	bool IsValid() const
	{
		return Flow.GetInterface() && Profile.GetInterface() && Formation.GetInterface() && Gacha.GetInterface() && Monsters && Skills;
	}
};

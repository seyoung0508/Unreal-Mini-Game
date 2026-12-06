#pragma once

#include "CoreMinimal.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/UI/SAUIInterfaces.h"

class USAMonsterCatalog;
class USASkillCatalog;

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

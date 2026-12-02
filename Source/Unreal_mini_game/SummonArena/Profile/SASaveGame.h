#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SummonArena/Core/SATypes.h"
#include "SASaveGame.generated.h"

/** 디스크 저장 포맷 (Saved/SaveGames/<SlotName>.sav). 내용은 저장 매체와 무관한 FSAProfileData 하나 */
UCLASS()
class UNREAL_MINI_GAME_API USASaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame)
	FSAProfileData Data;
};

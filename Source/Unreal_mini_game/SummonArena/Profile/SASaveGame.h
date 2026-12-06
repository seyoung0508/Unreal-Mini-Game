#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SummonArena/Core/SATypes.h"
#include "SASaveGame.generated.h"

UCLASS()
class UNREAL_MINI_GAME_API USASaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame)
	FSAProfileData Data;
};

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SummonArena/Core/SATypes.h"
#include "SAUIInterfaces.generated.h"

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAGameFlow : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAGameFlow
{
	GENERATED_BODY()
public:
	virtual bool RequestPull(int32 Count, FText& OutError) = 0;
	virtual void RequestOpenFormation() = 0;
	virtual void RequestStartBattle() = 0;
	virtual void RequestReturnToLobby() = 0;
	virtual void RequestResetProfile() = 0;
	virtual void RequestQuit() = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAProfileReader : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAProfileReader
{
	GENERATED_BODY()
public:
	virtual int32 GetGems() const = 0;
	virtual int32 GetCurrentStage() const = 0;
	virtual int32 GetPullsSinceSSR() const = 0;
	virtual void GetOwnedMonsters(TArray<FSAOwnedMonster>& OutMonsters) const = 0;
	virtual void GetFormationIds(TArray<FName>& OutIds) const = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAFormationEditor : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAFormationEditor
{
	GENERATED_BODY()
public:
	virtual bool ToggleFormationMember(FName MonsterId) = 0;
	virtual int32 GetMaxFormationSize() const = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAGachaInfo : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAGachaInfo
{
	GENERATED_BODY()
public:
	virtual int32 GetPullCost(int32 Count) const = 0;
	virtual float GetRarityRate(ESARarity Rarity) const = 0;
	virtual int32 GetHardPity() const = 0;
};

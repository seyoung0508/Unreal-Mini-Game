#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SummonArena/Core/SATypes.h"
#include "SAUIInterfaces.generated.h"

/*
 * =====================================================================
 *  UI 가 사용하는 인터페이스 (ISP / DIP)
 *
 *  ISAGameFlow       화면 전환 "요청"      -> ASASummonArenaGameMode
 *  ISAProfileReader  프로필 읽기 전용       -> USAProfileSubsystem
 *  ISAFormationEditor 편성 변경만           -> USAProfileSubsystem
 *  ISAGachaInfo      가챠 비용/확률 표시용   -> USAGachaSubsystem
 *
 *  위젯은 구체 서브시스템/게임모드를 include 하지 않는다.
 * =====================================================================
 */

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAGameFlow : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAGameFlow
{
	GENERATED_BODY()
public:
	/** 실패 시 OutError 에 표시용 메시지 */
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
	/** 편성에 있으면 제외, 없으면 추가. 가득 찼으면 false */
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

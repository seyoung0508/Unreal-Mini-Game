#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SummonArena/Core/SATypes.h"
#include "SummonArena/Combat/SACombatTypes.h"
#include "SAInterfaces.generated.h"

/*
 * =====================================================================
 *  전투 인터페이스 (ISP: 기능별로 잘게 나눔 / DIP: 사용자는 이것만 안다)
 *
 *  ISACombatant          팀, 생존 여부            유닛, 지휘관
 *  ISADamageable         피해 받기                유닛, 지휘관
 *  ISAHealable           회복 받기                유닛, 지휘관
 *  ISAModifiable         버프/디버프 받기          유닛, 지휘관
 *  ISAItemCollector      아이템 획득 가능          지휘관만
 *  ISACombatantQuery     생존 전투원 조회          CombatantRegistry
 *  ISASkillCostPool      EX 코스트                SkillCostPool
 *  ISARewardSink         전투 중 보너스 젬          RewardCalculator
 *  ISABattleCommands     스킬 발동 명령            BattleSession
 *  ISABattleStatus       HUD 용 읽기 전용 상태      BattleSession
 *  ISAFxService          이펙트 재생              ProceduralFxSubsystem
 *  ISAFloatingTextService 떠오르는 텍스트          ProceduralFxSubsystem
 *  ISASpawnPointProvider  스폰 위치               ArenaBuilder
 * =====================================================================
 */

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USACombatant : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISACombatant
{
	GENERATED_BODY()
public:
	virtual ESATeam GetTeam() const = 0;
	virtual bool IsAlive() const = 0;
	virtual float GetHealthPercent() const = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USADamageable : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISADamageable
{
	GENERATED_BODY()
public:
	/** 계약: 죽어 있으면 아무 효과 없이 bApplied=false 반환 */
	virtual FSADamageResult ReceiveDamage(const FSADamageRequest& Request) = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAHealable : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAHealable
{
	GENERATED_BODY()
public:
	/** 실제 회복량 반환 */
	virtual float ReceiveHeal(float Amount) = 0;
	virtual float GetMaxHealth() const = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAModifiable : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAModifiable
{
	GENERATED_BODY()
public:
	virtual void AddStatModifier(const FSAStatModifier& Modifier) = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAItemCollector : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAItemCollector
{
	GENERATED_BODY()
public:
	virtual bool CanCollectItems() const = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USACombatantQuery : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISACombatantQuery
{
	GENERATED_BODY()
public:
	virtual void GetLivingCombatants(ESATeam Team, TArray<AActor*>& OutActors) const = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USASkillCostPool : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISASkillCostPool
{
	GENERATED_BODY()
public:
	virtual float GetCurrentCost() const = 0;
	virtual float GetMaxCost() const = 0;
	virtual bool TrySpendCost(float Amount) = 0;
	virtual void AddCost(float Amount) = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USARewardSink : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISARewardSink
{
	GENERATED_BODY()
public:
	virtual void AddBonusGems(int32 Amount) = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USABattleCommands : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISABattleCommands
{
	GENERATED_BODY()
public:
	virtual bool TryActivateTeamSkill(int32 SlotIndex) = 0;
};

/** HUD 표시용 슬롯 정보 */
struct FSATeamSlotView
{
	FString Name;
	FString SkillName;
	float HealthPercent = 0.f;
	float SkillCost = 0.f;
	int32 Level = 1;
	bool bAlive = false;
	bool bSkillAffordable = false;
	ESAElement Element = ESAElement::Fire;
	ESARarity Rarity = ESARarity::R;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USABattleStatus : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISABattleStatus
{
	GENERATED_BODY()
public:
	virtual bool IsBattleRunning() const = 0;
	virtual int32 GetStage() const = 0;
	virtual int32 GetCurrentWave() const = 0;
	virtual int32 GetTotalWaves() const = 0;
	virtual int32 GetEnemiesRemaining() const = 0;
	virtual float GetCurrentCost() const = 0;
	virtual float GetMaxCost() const = 0;
	virtual float GetCommanderHealthPercent() const = 0;
	virtual int32 GetBonusGems() const = 0;
	virtual void GetTeamSlots(TArray<FSATeamSlotView>& OutSlots) const = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAFxService : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAFxService
{
	GENERATED_BODY()
public:
	virtual void PlayFx(const FSAFxRequest& Request) = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAFloatingTextService : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISAFloatingTextService
{
	GENERATED_BODY()
public:
	virtual void ShowText(const FSAFloatingTextRequest& Request) = 0;
};

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USASpawnPointProvider : public UInterface
{
	GENERATED_BODY()
};
class UNREAL_MINI_GAME_API ISASpawnPointProvider
{
	GENERATED_BODY()
public:
	virtual FTransform GetCommanderSpawn() const = 0;
	virtual FTransform GetAllySpawn(int32 SlotIndex) const = 0;
	virtual FTransform GetEnemySpawn(int32 SpawnIndex, FRandomStream& Rng) const = 0;
	virtual FTransform GetBossSpawn() const = 0;
};

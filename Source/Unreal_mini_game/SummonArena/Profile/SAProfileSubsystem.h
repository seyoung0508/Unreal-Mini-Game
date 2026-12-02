#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SATypes.h"
#include "SummonArena/Profile/SAProfileMapper.h"
#include "SummonArena/Profile/SAProfileStorage.h"
#include "SummonArena/UI/SAUIInterfaces.h"
#include "SAProfileSubsystem.generated.h"

class USACurrencyWallet;
class USAMonsterRoster;
class USATeamFormation;
class USAPityTracker;

DECLARE_MULTICAST_DELEGATE(FSAOnProfileChanged);

/**
 * 프로필 계층의 조립 루트.
 *  - 지갑/보유/편성/천장 객체를 만들고 수명을 관리
 *  - 저장/로드는 ISAProfileStorage 에, 변환은 FSAProfileMapper 에 위임
 * 객체는 한 번만 생성하고 이후에는 데이터만 교체하므로, 다른 시스템(가챠)이 들고 있는 참조가 무효화되지 않는다.
 */
UCLASS()
class UNREAL_MINI_GAME_API USAProfileSubsystem : public UGameInstanceSubsystem, public ISAProfileReader, public ISAFormationEditor
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	bool SaveProfile();
	bool ReloadProfile();
	/** 저장 삭제 후 신규 프로필로 */
	void ResetProfile();

	/** 저장 매체 교체 (클라우드 저장, 테스트 등) */
	void SetStorage(TScriptInterface<ISAProfileStorage> InStorage);

	USACurrencyWallet* GetWallet() const { return Wallet; }
	USAMonsterRoster* GetRoster() const { return Roster; }
	USATeamFormation* GetFormation() const { return Formation; }
	USAPityTracker* GetPityTracker() const { return PityTracker; }

	int32 GetStage() const { return Stage; }
	void SetStage(int32 NewStage);
	void AdvanceStage() { SetStage(Stage + 1); }

	/** 편성 순서대로 보유 정보(레벨 포함) */
	TArray<FSAOwnedMonster> GetFormationMembers() const;

	// ISAProfileReader (UI 읽기 전용)
	virtual int32 GetGems() const override;
	virtual int32 GetCurrentStage() const override { return Stage; }
	virtual int32 GetPullsSinceSSR() const override;
	virtual void GetOwnedMonsters(TArray<FSAOwnedMonster>& OutMonsters) const override;
	virtual void GetFormationIds(TArray<FName>& OutIds) const override;

	// ISAFormationEditor (변경 후 자동 저장)
	virtual bool ToggleFormationMember(FName MonsterId) override;
	virtual int32 GetMaxFormationSize() const override;

	/** 다른 시스템이 프로필을 바꾼 뒤 호출 -> UI 갱신 등 */
	void NotifyProfileChanged() { OnProfileChanged.Broadcast(); }
	FSAOnProfileChanged OnProfileChanged;

private:
	FSAProfileParts MakeParts() const;
	void ApplyNewProfile();

	UPROPERTY() TObjectPtr<USACurrencyWallet> Wallet;
	UPROPERTY() TObjectPtr<USAMonsterRoster> Roster;
	UPROPERTY() TObjectPtr<USATeamFormation> Formation;
	UPROPERTY() TObjectPtr<USAPityTracker> PityTracker;
	UPROPERTY() TScriptInterface<ISAProfileStorage> Storage;

	int32 Stage = 1;
};

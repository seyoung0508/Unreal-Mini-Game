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

UCLASS()
class UNREAL_MINI_GAME_API USAProfileSubsystem : public UGameInstanceSubsystem, public ISAProfileReader, public ISAFormationEditor
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	bool SaveProfile();
	bool ReloadProfile();
	void ResetProfile();

	void SetStorage(TScriptInterface<ISAProfileStorage> InStorage);

	USACurrencyWallet* GetWallet() const { return Wallet; }
	USAMonsterRoster* GetRoster() const { return Roster; }
	USATeamFormation* GetFormation() const { return Formation; }
	USAPityTracker* GetPityTracker() const { return PityTracker; }

	int32 GetStage() const { return Stage; }
	void SetStage(int32 NewStage);
	void AdvanceStage() { SetStage(Stage + 1); }

	TArray<FSAOwnedMonster> GetFormationMembers() const;

	virtual int32 GetGems() const override;
	virtual int32 GetCurrentStage() const override { return Stage; }
	virtual int32 GetPullsSinceSSR() const override;
	virtual void GetOwnedMonsters(TArray<FSAOwnedMonster>& OutMonsters) const override;
	virtual void GetFormationIds(TArray<FName>& OutIds) const override;

	virtual bool ToggleFormationMember(FName MonsterId) override;
	virtual int32 GetMaxFormationSize() const override;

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

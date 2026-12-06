#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAProfileStorage.generated.h"

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USAProfileStorage : public UInterface
{
	GENERATED_BODY()
};

class UNREAL_MINI_GAME_API ISAProfileStorage
{
	GENERATED_BODY()

public:
	virtual bool HasSavedProfile() const = 0;
	virtual bool SaveProfile(const FSAProfileData& Data) = 0;
	virtual bool LoadProfile(FSAProfileData& OutData) = 0;
	virtual bool DeleteProfile() = 0;
};

UCLASS()
class UNREAL_MINI_GAME_API USASaveGameStorage : public UObject, public ISAProfileStorage
{
	GENERATED_BODY()

public:
	void Configure(const FString& InSlotName, int32 InUserIndex);

	virtual bool HasSavedProfile() const override;
	virtual bool SaveProfile(const FSAProfileData& Data) override;
	virtual bool LoadProfile(FSAProfileData& OutData) override;
	virtual bool DeleteProfile() override;

private:
	UPROPERTY() FString SlotName = TEXT("SummonArena");
	UPROPERTY() int32 UserIndex = 0;
};

UCLASS()
class UNREAL_MINI_GAME_API USAMemoryProfileStorage : public UObject, public ISAProfileStorage
{
	GENERATED_BODY()

public:
	virtual bool HasSavedProfile() const override { return bHasData; }
	virtual bool SaveProfile(const FSAProfileData& Data) override { Stored = Data; bHasData = true; return true; }
	virtual bool LoadProfile(FSAProfileData& OutData) override { if (!bHasData) { return false; } OutData = Stored; return true; }
	virtual bool DeleteProfile() override { bHasData = false; Stored = FSAProfileData(); return true; }

private:
	UPROPERTY() FSAProfileData Stored;
	UPROPERTY() bool bHasData = false;
};

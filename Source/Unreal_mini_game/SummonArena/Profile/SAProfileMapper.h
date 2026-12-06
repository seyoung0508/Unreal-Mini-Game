#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypes.h"

class USACurrencyWallet;
class USAMonsterRoster;
class USATeamFormation;
class USAPityTracker;

struct FSAProfileParts
{
	USACurrencyWallet* Wallet = nullptr;
	USAMonsterRoster* Roster = nullptr;
	USATeamFormation* Formation = nullptr;
	USAPityTracker* Pity = nullptr;

	bool IsValid() const { return Wallet && Roster && Formation && Pity; }
};

class UNREAL_MINI_GAME_API FSAProfileMapper
{
public:
	static FSAProfileData Capture(const FSAProfileParts& Parts, int32 Stage);

	static int32 Apply(const FSAProfileData& Data, const FSAProfileParts& Parts);

	static FSAProfileData MakeNewProfile(int32 StartingGems, const TArray<FName>& StarterMonsterIds);
};

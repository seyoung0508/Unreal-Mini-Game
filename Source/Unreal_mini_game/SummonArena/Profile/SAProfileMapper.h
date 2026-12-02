#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypes.h"

class USACurrencyWallet;
class USAMonsterRoster;
class USATeamFormation;
class USAPityTracker;

/** 런타임 프로필 객체들 묶음 (소유하지 않는 참조) */
struct FSAProfileParts
{
	USACurrencyWallet* Wallet = nullptr;
	USAMonsterRoster* Roster = nullptr;
	USATeamFormation* Formation = nullptr;
	USAPityTracker* Pity = nullptr;

	bool IsValid() const { return Wallet && Roster && Formation && Pity; }
};

/**
 * 저장 데이터(FSAProfileData) <-> 런타임 객체 변환만 담당 (SRP).
 * 서브시스템 없이 단위 테스트할 수 있도록 상태 없는 정적 함수로 분리.
 */
class UNREAL_MINI_GAME_API FSAProfileMapper
{
public:
	static FSAProfileData Capture(const FSAProfileParts& Parts, int32 Stage);

	/** 데이터 적용. 잘못된 값은 정리하고, 반환값은 적용된 스테이지 */
	static int32 Apply(const FSAProfileData& Data, const FSAProfileParts& Parts);

	/** 신규 프로필: 시작 젬 + 스타터 몬스터 보유/편성 */
	static FSAProfileData MakeNewProfile(int32 StartingGems, const TArray<FName>& StarterMonsterIds);
};

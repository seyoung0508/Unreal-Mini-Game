#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SACurrencyWallet.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FSAOnGemsChanged, int32 /*NewGems*/);

/** 재화(젬) 증감만 담당 (SRP). 음수 잔액 불가. */
UCLASS()
class UNREAL_MINI_GAME_API USACurrencyWallet : public UObject
{
	GENERATED_BODY()

public:
	int32 GetGems() const { return Gems; }
	void SetGems(int32 NewGems);
	bool CanAfford(int32 Amount) const { return Amount >= 0 && Gems >= Amount; }
	bool TrySpend(int32 Amount);
	void Add(int32 Amount);

	FSAOnGemsChanged OnGemsChanged;

private:
	UPROPERTY()
	int32 Gems = 0;
};

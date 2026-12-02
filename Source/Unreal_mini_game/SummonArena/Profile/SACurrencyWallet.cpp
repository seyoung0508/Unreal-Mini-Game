#include "SummonArena/Profile/SACurrencyWallet.h"

void USACurrencyWallet::SetGems(int32 NewGems)
{
	Gems = FMath::Max(0, NewGems);
	OnGemsChanged.Broadcast(Gems);
}

bool USACurrencyWallet::TrySpend(int32 Amount)
{
	if (!CanAfford(Amount))
	{
		return false;
	}
	SetGems(Gems - Amount);
	return true;
}

void USACurrencyWallet::Add(int32 Amount)
{
	if (Amount > 0)
	{
		// 오버플로 방지
		const int64 Sum = static_cast<int64>(Gems) + Amount;
		SetGems(static_cast<int32>(FMath::Min<int64>(Sum, MAX_int32)));
	}
}

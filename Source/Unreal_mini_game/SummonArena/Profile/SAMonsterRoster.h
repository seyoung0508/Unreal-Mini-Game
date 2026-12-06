#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAMonsterRoster.generated.h"

struct FSARosterAddResult
{
	bool bIsNew = false;
	int32 LevelAfter = 1;
};

UCLASS()
class UNREAL_MINI_GAME_API USAMonsterRoster : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(int32 InMaxLevel) { MaxLevel = FMath::Max(1, InMaxLevel); }

	FSARosterAddResult AddMonster(FName Id);
	const FSAOwnedMonster* Find(FName Id) const;
	bool Owns(FName Id) const { return Find(Id) != nullptr; }

	const TArray<FSAOwnedMonster>& GetAll() const { return Owned; }
	void SetAll(const TArray<FSAOwnedMonster>& InOwned);
	void Clear() { Owned.Reset(); }
	int32 Num() const { return Owned.Num(); }
	int32 GetMaxLevel() const { return MaxLevel; }

private:
	UPROPERTY() TArray<FSAOwnedMonster> Owned;
	UPROPERTY() int32 MaxLevel = 10;
};

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAMonsterCatalog.generated.h"

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAMonsterCatalog : public UObject
{
	GENERATED_BODY()

public:
	virtual const FSAMonsterDefinition* FindMonster(FName Id) const
		PURE_VIRTUAL(USAMonsterCatalog::FindMonster, return nullptr;);

	virtual void GetMonstersByRarity(ESARarity Rarity, TArray<const FSAMonsterDefinition*>& OutMonsters) const
		PURE_VIRTUAL(USAMonsterCatalog::GetMonstersByRarity, );

	virtual const TArray<FSAMonsterDefinition>& GetAllMonsters() const
		PURE_VIRTUAL(USAMonsterCatalog::GetAllMonsters, static const TArray<FSAMonsterDefinition> Empty; return Empty;);
};

UCLASS()
class UNREAL_MINI_GAME_API USAJsonMonsterCatalog : public USAMonsterCatalog
{
	GENERATED_BODY()

public:
	bool LoadFromFile(const FString& FilePath, FString& OutError);
	bool LoadFromString(const FString& JsonText, FString& OutError);

	virtual const FSAMonsterDefinition* FindMonster(FName Id) const override;
	virtual void GetMonstersByRarity(ESARarity Rarity, TArray<const FSAMonsterDefinition*>& OutMonsters) const override;
	virtual const TArray<FSAMonsterDefinition>& GetAllMonsters() const override { return Data.Monsters; }

private:
	UPROPERTY()
	FSAMonsterDataFile Data;
};

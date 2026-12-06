#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAEnemyCatalog.generated.h"

UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAEnemyCatalog : public UObject
{
	GENERATED_BODY()

public:
	virtual const FSAMonsterDefinition* FindEnemy(FName Id) const
		PURE_VIRTUAL(USAEnemyCatalog::FindEnemy, return nullptr;);

	virtual const TArray<FSAMonsterDefinition>& GetAllEnemies() const
		PURE_VIRTUAL(USAEnemyCatalog::GetAllEnemies, static const TArray<FSAMonsterDefinition> Empty; return Empty;);
};

UCLASS()
class UNREAL_MINI_GAME_API USAJsonEnemyCatalog : public USAEnemyCatalog
{
	GENERATED_BODY()

public:
	bool LoadFromFile(const FString& FilePath, FString& OutError);
	bool LoadFromString(const FString& JsonText, FString& OutError);

	virtual const FSAMonsterDefinition* FindEnemy(FName Id) const override;
	virtual const TArray<FSAMonsterDefinition>& GetAllEnemies() const override { return Data.Enemies; }

private:
	UPROPERTY()
	FSAEnemyDataFile Data;
};

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAAppearanceCatalog.generated.h"

/** 외형 프리셋 조회 (추상) */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAAppearanceCatalog : public UObject
{
	GENERATED_BODY()

public:
	virtual const FSAAppearanceDefinition* FindAppearance(FName Id) const
		PURE_VIRTUAL(USAAppearanceCatalog::FindAppearance, return nullptr;);

	virtual const TArray<FSAAppearanceDefinition>& GetAllAppearances() const
		PURE_VIRTUAL(USAAppearanceCatalog::GetAllAppearances, static const TArray<FSAAppearanceDefinition> Empty; return Empty;);
};

/** Content/Data/Appearances.json 구현 */
UCLASS()
class UNREAL_MINI_GAME_API USAJsonAppearanceCatalog : public USAAppearanceCatalog
{
	GENERATED_BODY()

public:
	bool LoadFromFile(const FString& FilePath, FString& OutError);
	bool LoadFromString(const FString& JsonText, FString& OutError);

	virtual const FSAAppearanceDefinition* FindAppearance(FName Id) const override;
	virtual const TArray<FSAAppearanceDefinition>& GetAllAppearances() const override { return Data.Appearances; }

private:
	UPROPERTY()
	FSAAppearanceDataFile Data;
};

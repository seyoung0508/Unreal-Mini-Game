#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SAItemCatalog.generated.h"

/** 드롭 아이템 조회 (추상) */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USAItemCatalog : public UObject
{
	GENERATED_BODY()

public:
	virtual const FSAItemDefinition* FindItem(FName Id) const
		PURE_VIRTUAL(USAItemCatalog::FindItem, return nullptr;);

	virtual const TArray<FSAItemDefinition>& GetAllItems() const
		PURE_VIRTUAL(USAItemCatalog::GetAllItems, static const TArray<FSAItemDefinition> Empty; return Empty;);
};

/** Content/Data/Items.json 구현 */
UCLASS()
class UNREAL_MINI_GAME_API USAJsonItemCatalog : public USAItemCatalog
{
	GENERATED_BODY()

public:
	bool LoadFromFile(const FString& FilePath, FString& OutError);
	bool LoadFromString(const FString& JsonText, FString& OutError);

	virtual const FSAItemDefinition* FindItem(FName Id) const override;
	virtual const TArray<FSAItemDefinition>& GetAllItems() const override { return Data.Items; }

private:
	UPROPERTY()
	FSAItemDataFile Data;
};

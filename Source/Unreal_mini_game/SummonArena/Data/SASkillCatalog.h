#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SummonArena/Core/SATypes.h"
#include "SASkillCatalog.generated.h"

/** 스킬 정의 조회 (추상) */
UCLASS(Abstract)
class UNREAL_MINI_GAME_API USASkillCatalog : public UObject
{
	GENERATED_BODY()

public:
	virtual const FSASkillDefinition* FindSkill(FName Id) const
		PURE_VIRTUAL(USASkillCatalog::FindSkill, return nullptr;);

	virtual const TArray<FSASkillDefinition>& GetAllSkills() const
		PURE_VIRTUAL(USASkillCatalog::GetAllSkills, static const TArray<FSASkillDefinition> Empty; return Empty;);
};

/** Content/Data/Skills.json 구현 */
UCLASS()
class UNREAL_MINI_GAME_API USAJsonSkillCatalog : public USASkillCatalog
{
	GENERATED_BODY()

public:
	bool LoadFromFile(const FString& FilePath, FString& OutError);
	bool LoadFromString(const FString& JsonText, FString& OutError);

	virtual const FSASkillDefinition* FindSkill(FName Id) const override;
	virtual const TArray<FSASkillDefinition>& GetAllSkills() const override { return Data.Skills; }

private:
	UPROPERTY()
	FSASkillDataFile Data;
};

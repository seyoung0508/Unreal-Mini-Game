#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SummonArena/Data/SADataValidator.h"
#include "SADataSubsystem.generated.h"

class USAMonsterCatalog;
class USAEnemyCatalog;
class USASkillCatalog;
class USAAppearanceCatalog;
class USAItemCatalog;

UCLASS()
class UNREAL_MINI_GAME_API USADataSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	const USAMonsterCatalog* GetMonsterCatalog() const { return MonsterCatalog; }
	const USAEnemyCatalog* GetEnemyCatalog() const { return EnemyCatalog; }
	const USASkillCatalog* GetSkillCatalog() const { return SkillCatalog; }
	const USAAppearanceCatalog* GetAppearanceCatalog() const { return AppearanceCatalog; }
	const USAItemCatalog* GetItemCatalog() const { return ItemCatalog; }

	const FSADataValidationReport& Validate(const TSet<FName>& KnownTargetingTypes, const TSet<FName>& KnownEffectTypes, const TSet<FName>& KnownAttackTypes);

	const FSADataValidationReport& GetValidationReport() const { return ValidationReport; }
	bool IsUsingFallbackData() const { return bUsingFallback; }

private:
	void LoadCatalogs();
	void LoadStrings();

	UPROPERTY() TObjectPtr<USAMonsterCatalog> MonsterCatalog;
	UPROPERTY() TObjectPtr<USAEnemyCatalog> EnemyCatalog;
	UPROPERTY() TObjectPtr<USASkillCatalog> SkillCatalog;
	UPROPERTY() TObjectPtr<USAAppearanceCatalog> AppearanceCatalog;
	UPROPERTY() TObjectPtr<USAItemCatalog> ItemCatalog;

	FSADataValidationReport ValidationReport;
	bool bUsingFallback = false;
};

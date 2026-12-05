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

/**
 * 데이터 계층의 조립 루트(Composition Root).
 * 카탈로그 구현을 생성/로드하고 검증한 뒤, 외부에는 "추상 카탈로그"만 공개한다 (DIP).
 */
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

	/** 전략 레지스트리가 준비된 뒤 타입 키까지 포함해 다시 검증 */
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

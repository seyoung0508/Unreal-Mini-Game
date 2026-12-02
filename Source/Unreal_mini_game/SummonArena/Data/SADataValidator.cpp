#include "SummonArena/Data/SADataValidator.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Data/SAEnemyCatalog.h"
#include "SummonArena/Data/SASkillCatalog.h"
#include "SummonArena/Data/SAAppearanceCatalog.h"
#include "SummonArena/Data/SAItemCatalog.h"

FSADataValidationReport FSADataValidator::Validate(const FSADataValidationInput& Input)
{
	FSADataValidationReport Report;
	if (!Input.Monsters || !Input.Enemies || !Input.Skills)
	{
		Report.Errors.Add(TEXT("Validator: catalog is missing."));
		return Report;
	}

	ValidateUnits(Input.Monsters->GetAllMonsters(), TEXT("Monster"), Input, true, Report);
	ValidateUnits(Input.Enemies->GetAllEnemies(), TEXT("Enemy"), Input, false, Report);
	ValidateSkills(Input, Report);
	ValidateItems(Input, Report);

	// 가챠 풀: 등급마다 최소 1종
	for (const ESARarity Rarity : { ESARarity::R, ESARarity::SR, ESARarity::SSR })
	{
		TArray<const FSAMonsterDefinition*> Pool;
		Input.Monsters->GetMonstersByRarity(Rarity, Pool);
		if (Pool.Num() == 0)
		{
			Report.Errors.Add(FString::Printf(TEXT("Gacha pool for rarity %d is empty."), static_cast<int32>(Rarity)));
		}
	}

	if (Input.Enemies->GetAllEnemies().Num() == 0)
	{
		Report.Errors.Add(TEXT("Enemy list is empty."));
	}

	for (const FName& StarterId : Input.StarterMonsterIds)
	{
		if (!Input.Monsters->FindMonster(StarterId))
		{
			Report.Errors.Add(FString::Printf(TEXT("Starter monster '%s' does not exist."), *StarterId.ToString()));
		}
	}
	return Report;
}

void FSADataValidator::ValidateUnits(const TArray<FSAMonsterDefinition>& Units, const TCHAR* Label, const FSADataValidationInput& Input,
	bool bSkillRequired, FSADataValidationReport& Report)
{
	TSet<FName> SeenIds;
	for (int32 Index = 0; Index < Units.Num(); ++Index)
	{
		const FSAMonsterDefinition& Def = Units[Index];
		const FString Where = FString::Printf(TEXT("%s[%d] '%s'"), Label, Index, *Def.Id.ToString());

		if (Def.Id.IsNone())
		{
			Report.Errors.Add(Where + TEXT(": Id is empty."));
		}
		else if (SeenIds.Contains(Def.Id))
		{
			Report.Errors.Add(Where + TEXT(": duplicate Id."));
		}
		SeenIds.Add(Def.Id);

		if (Def.Name.IsEmpty())
		{
			Report.Warnings.Add(Where + TEXT(": Name is empty."));
		}
		if (Def.Stats.MaxHealth <= 0.f || Def.Stats.Attack < 0.f || Def.Stats.Defense < 0.f)
		{
			Report.Errors.Add(Where + TEXT(": MaxHealth must be > 0 and Attack/Defense >= 0."));
		}
		if (Def.Stats.AttackInterval <= 0.f || Def.Stats.AttackRange <= 0.f || Def.Stats.MoveSpeed <= 0.f)
		{
			Report.Errors.Add(Where + TEXT(": AttackInterval, AttackRange and MoveSpeed must be > 0."));
		}
		if (Def.Stats.CritChance < 0.f || Def.Stats.CritChance > 1.f)
		{
			Report.Errors.Add(Where + TEXT(": CritChance must be within 0..1."));
		}
		if (Def.BodyScale <= 0.f)
		{
			Report.Errors.Add(Where + TEXT(": BodyScale must be > 0."));
		}

		if (Def.SkillId.IsNone())
		{
			if (bSkillRequired)
			{
				Report.Errors.Add(Where + TEXT(": SkillId is required."));
			}
		}
		else if (!Input.Skills->FindSkill(Def.SkillId))
		{
			Report.Errors.Add(FString::Printf(TEXT("%s: SkillId '%s' not found in skill data."), *Where, *Def.SkillId.ToString()));
		}

		if (Input.Appearances && !Input.Appearances->FindAppearance(Def.AppearanceId))
		{
			Report.Errors.Add(FString::Printf(TEXT("%s: AppearanceId '%s' not found."), *Where, *Def.AppearanceId.ToString()));
		}

		if (Input.KnownAttackTypes.Num() > 0 && !Input.KnownAttackTypes.Contains(Def.BasicAttack.Type))
		{
			Report.Errors.Add(FString::Printf(TEXT("%s: unknown attack type '%s'."), *Where, *Def.BasicAttack.Type.ToString()));
		}
	}
}

void FSADataValidator::ValidateSkills(const FSADataValidationInput& Input, FSADataValidationReport& Report)
{
	TSet<FName> SeenIds;
	const TArray<FSASkillDefinition>& Skills = Input.Skills->GetAllSkills();
	for (int32 Index = 0; Index < Skills.Num(); ++Index)
	{
		const FSASkillDefinition& Skill = Skills[Index];
		const FString Where = FString::Printf(TEXT("Skill[%d] '%s'"), Index, *Skill.Id.ToString());

		if (Skill.Id.IsNone())
		{
			Report.Errors.Add(Where + TEXT(": Id is empty."));
		}
		else if (SeenIds.Contains(Skill.Id))
		{
			Report.Errors.Add(Where + TEXT(": duplicate Id."));
		}
		SeenIds.Add(Skill.Id);

		if (Skill.Cost < 0.f)
		{
			Report.Errors.Add(Where + TEXT(": Cost must be >= 0."));
		}
		ValidateEffectList(Where, Skill.Targeting, Skill.Effects, Input, Report);
	}
}

void FSADataValidator::ValidateItems(const FSADataValidationInput& Input, FSADataValidationReport& Report)
{
	if (!Input.Items)
	{
		return;
	}
	TSet<FName> SeenIds;
	const TArray<FSAItemDefinition>& Items = Input.Items->GetAllItems();
	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		const FSAItemDefinition& Item = Items[Index];
		const FString Where = FString::Printf(TEXT("Item[%d] '%s'"), Index, *Item.Id.ToString());
		if (Item.Id.IsNone() || SeenIds.Contains(Item.Id))
		{
			Report.Errors.Add(Where + TEXT(": Id is empty or duplicated."));
		}
		SeenIds.Add(Item.Id);
		if (Item.DropWeight < 0.f)
		{
			Report.Errors.Add(Where + TEXT(": DropWeight must be >= 0."));
		}
		ValidateEffectList(Where, Item.Targeting, Item.Effects, Input, Report);
	}
}

void FSADataValidator::ValidateEffectList(const FString& Where, const FSASkillTargeting& Targeting, const TArray<FSASkillEffectSpec>& Effects,
	const FSADataValidationInput& Input, FSADataValidationReport& Report)
{
	if (Targeting.Type.IsNone())
	{
		Report.Errors.Add(Where + TEXT(": Targeting.Type is empty."));
	}
	else if (Input.KnownTargetingTypes.Num() > 0 && !Input.KnownTargetingTypes.Contains(Targeting.Type))
	{
		Report.Errors.Add(FString::Printf(TEXT("%s: unknown targeting type '%s'."), *Where, *Targeting.Type.ToString()));
	}

	if (Effects.Num() == 0)
	{
		Report.Errors.Add(Where + TEXT(": at least one effect is required."));
	}
	for (const FSASkillEffectSpec& Effect : Effects)
	{
		if (Effect.Type.IsNone())
		{
			Report.Errors.Add(Where + TEXT(": effect Type is empty."));
		}
		else if (Input.KnownEffectTypes.Num() > 0 && !Input.KnownEffectTypes.Contains(Effect.Type))
		{
			Report.Errors.Add(FString::Printf(TEXT("%s: unknown effect type '%s'."), *Where, *Effect.Type.ToString()));
		}
	}
}

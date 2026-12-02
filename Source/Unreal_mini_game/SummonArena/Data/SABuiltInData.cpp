#include "SummonArena/Data/SABuiltInData.h"

namespace
{
	const char* const GMonsters = R"JSON({ "Monsters": [
  { "Id": "pebble_golem", "Name": "Pebble Golem", "Rarity": "R", "Element": "Nature", "Role": "Tank", "AppearanceId": "tank",
    "Stats": { "MaxHealth": 2200, "Attack": 90, "Defense": 60, "MoveSpeed": 320, "AttackRange": 170, "AttackInterval": 1.3, "CritChance": 0.05 },
    "BasicAttack": { "Type": "Melee", "Targeting": "Nearest" }, "SkillId": "skill_rock_toss" },
  { "Id": "bubble_slime", "Name": "Bubble Slime", "Rarity": "R", "Element": "Water", "Role": "Healer", "AppearanceId": "healer",
    "Stats": { "MaxHealth": 1700, "Attack": 85, "Defense": 35, "MoveSpeed": 340, "AttackRange": 600, "AttackInterval": 1.3, "CritChance": 0.05 },
    "BasicAttack": { "Type": "Ranged", "Targeting": "Nearest" }, "SkillId": "skill_splash_heal" },
  { "Id": "tide_knight", "Name": "Tide Knight", "Rarity": "SR", "Element": "Water", "Role": "Striker", "AppearanceId": "striker",
    "Stats": { "MaxHealth": 2400, "Attack": 150, "Defense": 50, "MoveSpeed": 420, "AttackRange": 170, "AttackInterval": 1.0, "CritChance": 0.15 },
    "BasicAttack": { "Type": "Melee", "Targeting": "Nearest" }, "SkillId": "skill_rock_toss" },
  { "Id": "aurora_drake", "Name": "Aurora Drake", "Rarity": "SSR", "Element": "Light", "Role": "Shooter", "AppearanceId": "shooter", "BodyScale": 1.15,
    "Stats": { "MaxHealth": 2600, "Attack": 190, "Defense": 45, "MoveSpeed": 380, "AttackRange": 750, "AttackInterval": 1.1, "CritChance": 0.2 },
    "BasicAttack": { "Type": "Ranged", "Targeting": "Nearest" }, "SkillId": "skill_splash_heal" }
] })JSON";

	const char* const GEnemies = R"JSON({ "Enemies": [
  { "Id": "grunt_goo", "Name": "Goo", "Rarity": "R", "Element": "Water", "Role": "Healer", "AppearanceId": "slime",
    "Stats": { "MaxHealth": 900, "Attack": 70, "Defense": 25, "MoveSpeed": 300, "AttackRange": 160, "AttackInterval": 1.4, "CritChance": 0.05 },
    "BasicAttack": { "Type": "Melee", "Targeting": "Nearest" }, "SkillId": "skill_rock_toss" }
] })JSON";

	const char* const GSkills = R"JSON({ "Skills": [
  { "Id": "skill_rock_toss", "Name": "Rock Toss", "Cost": 3,
    "Targeting": { "Type": "NearestEnemyArea", "Params": { "Radius": 320 } },
    "Effects": [ { "Type": "Damage", "Params": { "AttackRatio": 1.6 } } ], "FxPreset": "Shockwave" },
  { "Id": "skill_splash_heal", "Name": "Splash Heal", "Cost": 3,
    "Targeting": { "Type": "AllAllies", "Params": { } },
    "Effects": [ { "Type": "Heal", "Params": { "AttackRatio": 1.4 } } ], "FxPreset": "Heal" }
] })JSON";
}

FString SABuiltInData::MonstersJson() { return FString(UTF8_TO_TCHAR(GMonsters)); }
FString SABuiltInData::EnemiesJson()  { return FString(UTF8_TO_TCHAR(GEnemies)); }
FString SABuiltInData::SkillsJson()   { return FString(UTF8_TO_TCHAR(GSkills)); }

#pragma once

#include "CoreMinimal.h"

/**
 * JSON 파일이 없거나 손상됐을 때 사용하는 최소 데이터 (등급별 1종 + 적 1종 + 해당 스킬).
 * 패키지에서 데이터 파일이 누락되어도 게임이 실행되도록 하는 안전장치.
 */
namespace SABuiltInData
{
	UNREAL_MINI_GAME_API FString MonstersJson();
	UNREAL_MINI_GAME_API FString EnemiesJson();
	UNREAL_MINI_GAME_API FString SkillsJson();
	UNREAL_MINI_GAME_API FString AppearancesJson();
	UNREAL_MINI_GAME_API FString ItemsJson();
}

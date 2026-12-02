#pragma once

#include "CoreMinimal.h"

class UInputAction;
class UInputMappingContext;

/** 지휘관 입력 묶음 */
struct FSACommanderInput
{
	UInputMappingContext* Context = nullptr;
	UInputAction* Move = nullptr;
	UInputAction* Fire = nullptr;
	TArray<UInputAction*> Skills;
};

/**
 * Enhanced Input 액션/매핑 컨텍스트를 .uasset 없이 코드로 생성 (용량 0, SRP).
 *   WASD -> Move(Axis2D) : W/S 는 SwizzleAxis 로 Y축, S/A 는 Negate
 *   Space, 좌클릭 -> Fire
 *   1, 2, 3 -> Skill 슬롯
 * 키를 바꾸려면 이 파일만 수정한다.
 */
class UNREAL_MINI_GAME_API FSARuntimeInputFactory
{
public:
	static FSACommanderInput CreateCommanderInput(UObject* Outer);
};

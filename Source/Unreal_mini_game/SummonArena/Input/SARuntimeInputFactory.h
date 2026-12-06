#pragma once

#include "CoreMinimal.h"

class UInputAction;
class UInputMappingContext;

struct FSACommanderInput
{
	UInputMappingContext* Context = nullptr;
	UInputAction* Move = nullptr;
	UInputAction* Fire = nullptr;
	TArray<UInputAction*> Skills;
};

class UNREAL_MINI_GAME_API FSARuntimeInputFactory
{
public:
	static FSACommanderInput CreateCommanderInput(UObject* Outer);
};

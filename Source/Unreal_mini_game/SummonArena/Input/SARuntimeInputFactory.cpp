#include "SummonArena/Input/SARuntimeInputFactory.h"
#include "InputAction.h"
#include "InputCoreTypes.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

FSACommanderInput FSARuntimeInputFactory::CreateCommanderInput(UObject* Outer)
{
	FSACommanderInput Input;
	if (!Outer)
	{
		return Input;
	}

	UInputMappingContext* Context = NewObject<UInputMappingContext>(Outer, TEXT("IMC_SACommander"));
	Input.Context = Context;

	Input.Move = NewObject<UInputAction>(Outer, TEXT("IA_SAMove"));
	Input.Move->ValueType = EInputActionValueType::Axis2D;

	auto MapMove = [Context, &Input](const FKey& Key, bool bSwizzle, bool bNegate)
	{
		FEnhancedActionKeyMapping& Mapping = Context->MapKey(Input.Move, Key);
		if (bSwizzle)
		{
			Mapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(Context)); // 기본 순서 YXZ: X 입력 -> Y 축
		}
		if (bNegate)
		{
			Mapping.Modifiers.Add(NewObject<UInputModifierNegate>(Context));
		}
	};
	MapMove(EKeys::W, true, false);
	MapMove(EKeys::S, true, true);
	MapMove(EKeys::D, false, false);
	MapMove(EKeys::A, false, true);

	Input.Fire = NewObject<UInputAction>(Outer, TEXT("IA_SAFire"));
	Input.Fire->ValueType = EInputActionValueType::Boolean;
	Context->MapKey(Input.Fire, EKeys::SpaceBar);
	Context->MapKey(Input.Fire, EKeys::LeftMouseButton);

	const FKey SkillKeys[] = { EKeys::One, EKeys::Two, EKeys::Three };
	for (int32 Index = 0; Index < static_cast<int32>(UE_ARRAY_COUNT(SkillKeys)); ++Index)
	{
		UInputAction* Action = NewObject<UInputAction>(Outer, *FString::Printf(TEXT("IA_SASkill%d"), Index + 1));
		Action->ValueType = EInputActionValueType::Boolean;
		Context->MapKey(Action, SkillKeys[Index]);
		Input.Skills.Add(Action);
	}
	return Input;
}

#pragma once

#include "CoreMinimal.h"
#include "Misc/StringFormatArg.h"
#include "SummonArena/Core/SATypes.h"

namespace SAText
{
	UNREAL_MINI_GAME_API void SetTable(const TMap<FString, FString>& InTable);
	UNREAL_MINI_GAME_API int32 Num();

	UNREAL_MINI_GAME_API FString Get(const TCHAR* Key, const TCHAR* Fallback);
	UNREAL_MINI_GAME_API FString Format(const TCHAR* Key, const TCHAR* Fallback, const FStringFormatOrderedArguments& Args);

	UNREAL_MINI_GAME_API FString Element(ESAElement Element);
	UNREAL_MINI_GAME_API FString Role(ESARole Role);
	UNREAL_MINI_GAME_API FString Rarity(ESARarity Rarity);
}

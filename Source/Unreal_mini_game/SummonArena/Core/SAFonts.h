#pragma once

#include "CoreMinimal.h"
#include "Fonts/SlateFontInfo.h"

namespace SAFonts
{
	UNREAL_MINI_GAME_API FSlateFontInfo Make(int32 Size);

	UNREAL_MINI_GAME_API bool HasKoreanFont();

	UNREAL_MINI_GAME_API FString GetFontFilePath();
}

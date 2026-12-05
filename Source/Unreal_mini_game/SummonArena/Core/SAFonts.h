#pragma once

#include "CoreMinimal.h"
#include "Fonts/SlateFontInfo.h"

/**
 * 한글 폰트 제공.
 * 엔진 기본 폰트(Roboto)에는 한글 글리프가 없어 패키지에서 한글이 네모로 깨진다.
 * Content/Fonts/Pretendard-Regular.ttf (SIL OFL) 을 폰트 에셋 임포트 없이 런타임에 파일로 직접 로드한다.
 * 파일이 없으면 엔진 기본 폰트로 대체한다.
 */
namespace SAFonts
{
	/** UMG 텍스트용 폰트 (크기 지정) */
	UNREAL_MINI_GAME_API FSlateFontInfo Make(int32 Size);

	/** 한글 폰트 파일이 존재하는지 */
	UNREAL_MINI_GAME_API bool HasKoreanFont();

	UNREAL_MINI_GAME_API FString GetFontFilePath();
}

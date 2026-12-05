#pragma once

#include "CoreMinimal.h"
#include "Misc/StringFormatArg.h"
#include "SummonArena/Core/SATypes.h"

/**
 * 게임 내 표시 문구 테이블 (Content/Data/Strings.json).
 * - 화면 코드는 "키 + 영어 기본값" 만 알고, 실제 문구(한글)는 데이터에서 온다 -> 문구 수정/번역 시 코드 수정 없음 (OCP)
 * - 한글을 C++ 소스에 직접 쓰지 않으므로 소스 인코딩 문제가 생기지 않는다
 * - 서식: "{0}" "{1}" 자리표시자 (FString::Format)
 */
namespace SAText
{
	UNREAL_MINI_GAME_API void SetTable(const TMap<FString, FString>& InTable);
	UNREAL_MINI_GAME_API int32 Num();

	/** 키가 없으면 Fallback(영어) 반환 */
	UNREAL_MINI_GAME_API FString Get(const TCHAR* Key, const TCHAR* Fallback);
	UNREAL_MINI_GAME_API FString Format(const TCHAR* Key, const TCHAR* Fallback, const FStringFormatOrderedArguments& Args);

	UNREAL_MINI_GAME_API FString Element(ESAElement Element);
	UNREAL_MINI_GAME_API FString Role(ESARole Role);
	/** 등급은 SSR/SR/R 그대로 사용 */
	UNREAL_MINI_GAME_API FString Rarity(ESARarity Rarity);
}

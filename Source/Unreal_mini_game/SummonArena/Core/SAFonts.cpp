#include "SummonArena/Core/SAFonts.h"
#include "SummonArena/Core/SALog.h"
#include "Fonts/CompositeFont.h"
#include "Misc/Paths.h"
#include "Styling/CoreStyle.h"

namespace
{
	TSharedPtr<const FCompositeFont> GetKoreanCompositeFont()
	{
		static TSharedPtr<const FCompositeFont> Cached;
		static bool bTried = false;
		if (!bTried)
		{
			bTried = true;
			const FString Path = SAFonts::GetFontFilePath();
			if (FPaths::FileExists(Path))
			{
				// 파일 경로 기반 폰트 (UFontFace 에셋 불필요). LazyLoad: 처음 쓸 때 파일 전체를 메모리에 올림
				Cached = MakeShared<FCompositeFont>(NAME_None, Path, EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
				UE_LOG(LogSummonArena, Log, TEXT("Korean font loaded: %s"), *Path);
			}
			else
			{
				UE_LOG(LogSummonArena, Warning, TEXT("Korean font not found (%s). Hangul may not render."), *Path);
			}
		}
		return Cached;
	}
}

FString SAFonts::GetFontFilePath()
{
	return FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Fonts"), TEXT("Pretendard-Regular.ttf"));
}

bool SAFonts::HasKoreanFont()
{
	return GetKoreanCompositeFont().IsValid();
}

FSlateFontInfo SAFonts::Make(int32 Size)
{
	if (TSharedPtr<const FCompositeFont> Font = GetKoreanCompositeFont())
	{
		return FSlateFontInfo(Font, static_cast<float>(Size));
	}
	return FCoreStyle::GetDefaultFontStyle("Regular", Size);
}

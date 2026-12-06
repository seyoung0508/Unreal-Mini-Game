#pragma once

#include "CoreMinimal.h"
#include "JsonObjectConverter.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

class FSAJsonLoader
{
public:
	static bool ReadTextFile(const FString& FilePath, FString& OutText, FString& OutError)
	{
		if (!FPaths::FileExists(FilePath))
		{
			OutError = FString::Printf(TEXT("File not found: %s"), *FilePath);
			return false;
		}
		if (!FFileHelper::LoadFileToString(OutText, *FilePath))
		{
			OutError = FString::Printf(TEXT("Failed to read: %s"), *FilePath);
			return false;
		}
		return true;
	}

	template <typename TStruct>
	static bool ParseStruct(const FString& JsonText, TStruct& OutStruct, FString& OutError)
	{
		TStruct Parsed;
		if (!FJsonObjectConverter::JsonObjectStringToUStruct(JsonText, &Parsed, 0, 0))
		{
			OutError = FString::Printf(TEXT("JSON parse failed for %s"), *TStruct::StaticStruct()->GetName());
			return false;
		}
		OutStruct = MoveTemp(Parsed);
		return true;
	}

	template <typename TStruct>
	static bool LoadStruct(const FString& FilePath, TStruct& OutStruct, FString& OutError)
	{
		FString Text;
		return ReadTextFile(FilePath, Text, OutError) && ParseStruct(Text, OutStruct, OutError);
	}
};

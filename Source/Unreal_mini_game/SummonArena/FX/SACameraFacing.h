#pragma once

#include "CoreMinimal.h"

class USceneComponent;

/** 월드 텍스트/체력바를 카메라 쪽으로 회전 (빌보드) */
namespace SACameraFacing
{
	UNREAL_MINI_GAME_API void FaceCamera(USceneComponent* Component);
	UNREAL_MINI_GAME_API bool GetCameraLocation(const UObject* WorldContext, FVector& OutLocation);
}

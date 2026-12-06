#pragma once

#include "CoreMinimal.h"

class USceneComponent;

namespace SACameraFacing
{
	UNREAL_MINI_GAME_API void FaceCamera(USceneComponent* Component);
	UNREAL_MINI_GAME_API bool GetCameraLocation(const UObject* WorldContext, FVector& OutLocation);
}

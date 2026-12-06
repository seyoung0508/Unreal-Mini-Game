#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypes.h"

class AActor;
class UStaticMesh;
class UMaterialInterface;
class USceneComponent;
class UStaticMeshComponent;

namespace SAAssets
{
	UNREAL_MINI_GAME_API UStaticMesh* GetMesh(ESAShape Shape);
	UNREAL_MINI_GAME_API UMaterialInterface* GetBaseMaterial();

	UNREAL_MINI_GAME_API void ApplyShape(UStaticMeshComponent* Component, ESAShape Shape, const FLinearColor& Color);
	UNREAL_MINI_GAME_API void ApplyColor(UStaticMeshComponent* Component, const FLinearColor& Color);

	UNREAL_MINI_GAME_API UStaticMeshComponent* CreateVisualPart(AActor* Owner, USceneComponent* Parent, FName Name);

	UNREAL_MINI_GAME_API UStaticMeshComponent* SpawnVisualPart(AActor* Owner, USceneComponent* Parent);
}

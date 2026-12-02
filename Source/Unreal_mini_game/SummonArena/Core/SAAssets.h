#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypes.h"

class AActor;
class UStaticMesh;
class UMaterialInterface;
class USceneComponent;
class UStaticMeshComponent;

/**
 * 엔진 기본 도형/머티리얼 접근 (외부 에셋 0개 정책).
 * /Engine/BasicShapes 의 메시와 BasicShapeMaterial("Color" 파라미터)을 동적 머티리얼로 사용한다.
 */
namespace SAAssets
{
	UNREAL_MINI_GAME_API UStaticMesh* GetMesh(ESAShape Shape);
	UNREAL_MINI_GAME_API UMaterialInterface* GetBaseMaterial();

	/** 메시 + 색 적용 (런타임 전용) */
	UNREAL_MINI_GAME_API void ApplyShape(UStaticMeshComponent* Component, ESAShape Shape, const FLinearColor& Color);
	UNREAL_MINI_GAME_API void ApplyColor(UStaticMeshComponent* Component, const FLinearColor& Color);

	/** 생성자 전용: 충돌 없는 시각용 메시 컴포넌트 */
	UNREAL_MINI_GAME_API UStaticMeshComponent* CreateVisualPart(AActor* Owner, USceneComponent* Parent, FName Name);

	/** 런타임 전용: 충돌 없는 시각용 메시 컴포넌트를 동적으로 생성/등록 */
	UNREAL_MINI_GAME_API UStaticMeshComponent* SpawnVisualPart(AActor* Owner, USceneComponent* Parent);
}

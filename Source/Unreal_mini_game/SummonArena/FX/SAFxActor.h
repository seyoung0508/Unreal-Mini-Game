#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SATypes.h"
#include "SAFxActor.generated.h"

class UStaticMeshComponent;
class UPointLightComponent;

/** 도형 이펙트 사양 */
struct FSAShapeFxSpec
{
	ESAShape Shape = ESAShape::Sphere;
	FLinearColor Color = FLinearColor::White;
	float Duration = 0.4f;
	FVector StartScale = FVector(0.2f);
	FVector EndScale = FVector(1.5f);
	FVector Velocity = FVector::ZeroVector;
	float LightIntensity = 30.f;   // cd
	float LightRadius = 600.f;
};

/**
 * 기본 도형이 ease-out 으로 커지거나 줄어들며, 머티리얼 색이 어두워지고(페이드) 포인트 라이트가 꺼지는 이펙트.
 * 빛기둥, 충격파, 폭발 구체 등에 사용.
 */
UCLASS()
class UNREAL_MINI_GAME_API ASAFxActor : public AActor
{
	GENERATED_BODY()

public:
	ASAFxActor();

	void InitFx(const FSAShapeFxSpec& InSpec);
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> Light;

	FSAShapeFxSpec Spec;
	float Elapsed = 0.f;
	bool bInitialized = false;
};

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SAHitFlashComponent.generated.h"

class UStaticMeshComponent;

/**
 * 머티리얼 이펙트: 피격/회복/버프 시 동적 머티리얼 색을 순간적으로 바꿨다가 원래 색으로 되돌린다.
 * + 피격 시 몸이 살짝 부풀었다 돌아오는 펄스.
 */
UCLASS(ClassGroup = (SummonArena))
class UNREAL_MINI_GAME_API USAHitFlashComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USAHitFlashComponent();

	void RegisterParts(const TArray<UStaticMeshComponent*>& InParts, const TArray<FLinearColor>& InBaseColors, USceneComponent* InPulseTarget, float InBaseScale);
	void Flash(const FLinearColor& FlashColor, float Duration = 0.15f, float PulseStrength = 0.15f);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	void ApplyBlend(float Alpha);

	TArray<TWeakObjectPtr<UStaticMeshComponent>> Parts;
	TArray<FLinearColor> BaseColors;
	TWeakObjectPtr<USceneComponent> PulseTarget;
	float BaseScale = 1.f;

	FLinearColor CurrentFlashColor = FLinearColor::White;
	float FlashDuration = 0.f;
	float FlashRemaining = 0.f;
	float Pulse = 0.f;
};

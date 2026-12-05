#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SAFloatingTextActor.generated.h"

class USAWorldTextComponent;

/** 데미지 숫자 / 스킬명 / 배너 등 떠오르는 월드 텍스트 (팝 -> 상승 -> 축소 소멸) */
UCLASS()
class UNREAL_MINI_GAME_API ASAFloatingTextActor : public AActor
{
	GENERATED_BODY()

public:
	ASAFloatingTextActor();

	void InitText(const FString& InText, const FLinearColor& Color, float Scale, float InLifetime, const FVector& InDrift);
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWorldTextComponent> Text;

	float Age = 0.f;
	float Lifetime = 0.9f;
	float BaseScale = 1.f;
	FVector Drift = FVector::ZeroVector;
};

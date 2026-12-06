#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "SAWorldHealthBarComponent.generated.h"

class UStaticMeshComponent;

UCLASS(ClassGroup = (SummonArena))
class UNREAL_MINI_GAME_API USAWorldHealthBarComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	USAWorldHealthBarComponent();

	void SetPercent(float InPercent);
	void SetFillColor(const FLinearColor& InColor);

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	static constexpr float BarWidth = 100.f;
	static constexpr float BarHeight = 9.f;

private:
	void Refresh();

	UPROPERTY() TObjectPtr<UStaticMeshComponent> Background;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> Fill;

	float Percent = 1.f;
	FLinearColor FillColor = FLinearColor::Green;
};

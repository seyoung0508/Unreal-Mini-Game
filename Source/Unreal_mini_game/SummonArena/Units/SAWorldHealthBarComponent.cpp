#include "SummonArena/Units/SAWorldHealthBarComponent.h"
#include "SummonArena/Core/SAAssets.h"
#include "SummonArena/FX/SACameraFacing.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Actor.h"

USAWorldHealthBarComponent::USAWorldHealthBarComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetUsingAbsoluteRotation(true);
}

void USAWorldHealthBarComponent::BeginPlay()
{
	Super::BeginPlay();
	AActor* Owner = GetOwner();
	Background = SAAssets::SpawnVisualPart(Owner, this);
	Fill = SAAssets::SpawnVisualPart(Owner, this);
	if (Background && Fill)
	{
		SAAssets::ApplyShape(Background, ESAShape::Cube, FLinearColor(0.02f, 0.02f, 0.03f));
		SAAssets::ApplyShape(Fill, ESAShape::Cube, FillColor);
		Background->SetCastShadow(false);
		Fill->SetCastShadow(false);
		Background->SetRelativeScale3D(FVector(0.02f, (BarWidth + 4.f) / 100.f, (BarHeight + 4.f) / 100.f));
	}
	Refresh();
}

void USAWorldHealthBarComponent::SetPercent(float InPercent)
{
	Percent = FMath::Clamp(InPercent, 0.f, 1.f);
	Refresh();
}

void USAWorldHealthBarComponent::SetFillColor(const FLinearColor& InColor)
{
	FillColor = InColor;
	if (Fill)
	{
		SAAssets::ApplyColor(Fill, FillColor);
	}
}

void USAWorldHealthBarComponent::Refresh()
{
	if (!Fill)
	{
		return;
	}
	const float Width = FMath::Max(0.001f, BarWidth * Percent);
	// 왼쪽 정렬: 줄어든 만큼 중심을 왼쪽(-Y)으로 이동, 배경보다 카메라 쪽(+X)으로 살짝 띄움
	Fill->SetRelativeLocation(FVector(1.5f, -(BarWidth - Width) * 0.5f, 0.f));
	Fill->SetRelativeScale3D(FVector(0.02f, Width / 100.f, BarHeight / 100.f));
	Fill->SetVisibility(Percent > 0.f);
}

void USAWorldHealthBarComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	SACameraFacing::FaceCamera(this);
}

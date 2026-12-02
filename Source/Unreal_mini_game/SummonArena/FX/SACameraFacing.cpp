#include "SummonArena/FX/SACameraFacing.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

bool SACameraFacing::GetCameraLocation(const UObject* WorldContext, FVector& OutLocation)
{
	const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
	const APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
	if (!PC || !PC->PlayerCameraManager)
	{
		return false;
	}
	OutLocation = PC->PlayerCameraManager->GetCameraLocation();
	return true;
}

void SACameraFacing::FaceCamera(USceneComponent* Component)
{
	FVector CameraLocation;
	if (Component && GetCameraLocation(Component, CameraLocation))
	{
		Component->SetWorldRotation((CameraLocation - Component->GetComponentLocation()).Rotation());
	}
}

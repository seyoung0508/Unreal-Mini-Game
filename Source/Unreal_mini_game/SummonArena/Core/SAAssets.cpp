#include "SummonArena/Core/SAAssets.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace
{
	const TCHAR* const GShapePaths[] =
	{
		TEXT("/Engine/BasicShapes/Sphere.Sphere"),
		TEXT("/Engine/BasicShapes/Cube.Cube"),
		TEXT("/Engine/BasicShapes/Cylinder.Cylinder"),
		TEXT("/Engine/BasicShapes/Cone.Cone"),
		TEXT("/Engine/BasicShapes/Plane.Plane"),
	};
	constexpr int32 GShapeCount = static_cast<int32>(UE_ARRAY_COUNT(GShapePaths));
	const TCHAR* const GBaseMaterialPath = TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial");

	void ConfigureVisualPart(UStaticMeshComponent* Part)
	{
		Part->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Part->SetGenerateOverlapEvents(false);
		Part->SetCanEverAffectNavigation(false);
	}
}

UStaticMesh* SAAssets::GetMesh(ESAShape Shape)
{
	// 약참조 캐시: GC 로 해제되면 다시 로드 (댕글링 포인터 방지)
	static TWeakObjectPtr<UStaticMesh> Cache[GShapeCount];
	const int32 Index = FMath::Clamp(static_cast<int32>(Shape), 0, GShapeCount - 1);
	if (!Cache[Index].IsValid())
	{
		Cache[Index] = LoadObject<UStaticMesh>(nullptr, GShapePaths[Index]);
	}
	return Cache[Index].Get();
}

UMaterialInterface* SAAssets::GetBaseMaterial()
{
	static TWeakObjectPtr<UMaterialInterface> Cache;
	if (!Cache.IsValid())
	{
		Cache = LoadObject<UMaterialInterface>(nullptr, GBaseMaterialPath);
	}
	return Cache.Get();
}

void SAAssets::ApplyColor(UStaticMeshComponent* Component, const FLinearColor& Color)
{
	if (!Component)
	{
		return;
	}
	UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(Component->GetMaterial(0));
	if (!MID)
	{
		MID = UMaterialInstanceDynamic::Create(GetBaseMaterial(), Component);
		Component->SetMaterial(0, MID);
	}
	if (MID)
	{
		MID->SetVectorParameterValue(TEXT("Color"), Color);
	}
}

void SAAssets::ApplyShape(UStaticMeshComponent* Component, ESAShape Shape, const FLinearColor& Color)
{
	if (!Component)
	{
		return;
	}
	Component->SetStaticMesh(GetMesh(Shape));
	ApplyColor(Component, Color);
}

UStaticMeshComponent* SAAssets::CreateVisualPart(AActor* Owner, USceneComponent* Parent, FName Name)
{
	UStaticMeshComponent* Part = Owner->CreateDefaultSubobject<UStaticMeshComponent>(Name);
	Part->SetupAttachment(Parent);
	ConfigureVisualPart(Part);
	return Part;
}

UStaticMeshComponent* SAAssets::SpawnVisualPart(AActor* Owner, USceneComponent* Parent)
{
	if (!Owner || !Parent)
	{
		return nullptr;
	}
	UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(Owner);
	ConfigureVisualPart(Part);
	Part->SetMobility(EComponentMobility::Movable);
	Part->SetupAttachment(Parent);
	Part->RegisterComponent();
	Owner->AddInstanceComponent(Part);
	return Part;
}

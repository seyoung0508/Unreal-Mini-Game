#include "SummonArena/Units/SAAppearanceBuilder.h"
#include "SummonArena/Core/SAAssets.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

FLinearColor FSAAppearanceBuilder::ResolveColor(const FSAAppearancePart& Part, const FSAAppearanceContext& Context)
{
	const bool bEnemy = Context.Team == ESATeam::Enemy;
	FLinearColor Element = SAStyle::ElementColor(Context.Element);
	if (bEnemy)
	{
		Element = Element * 0.55f; // 적은 어둡게
	}

	FLinearColor Color;
	switch (Part.Color)
	{
	case ESAColorSource::ElementLight: Color = Element * 0.75f + FLinearColor::White * 0.25f; break;
	case ESAColorSource::ElementDark:  Color = Element * 0.5f; break;
	case ESAColorSource::Rarity:       Color = SAStyle::RarityColor(Context.Rarity); break;
	case ESAColorSource::Eye:          Color = bEnemy ? FLinearColor(1.f, 0.05f, 0.05f) : FLinearColor(0.03f, 0.03f, 0.06f); break;
	case ESAColorSource::Fixed:        Color = Part.FixedColor; break;
	case ESAColorSource::Element:
	default:                           Color = Element; break;
	}
	Color.A = 1.f;
	return Color;
}

bool FSAAppearanceBuilder::ShouldShow(const FSAAppearancePart& Part, const FSAAppearanceContext& Context)
{
	if (Part.bBossOnly && !Context.bIsBoss)
	{
		return false;
	}
	return Context.Rarity >= Part.MinRarity;
}

FSABuiltAppearance FSAAppearanceBuilder::Build(AActor* Owner, USceneComponent* VisualRoot, const FSAAppearanceDefinition* Definition, const FSAAppearanceContext& Context)
{
	FSABuiltAppearance Built;
	if (!Owner || !VisualRoot)
	{
		return Built;
	}

	FSAAppearanceDefinition Fallback;
	if (!Definition)
	{
		FSAAppearancePart Body;
		Body.Shape = ESAShape::Sphere;
		Body.Offset = FVector(0.f, 0.f, 50.f);
		Fallback.Parts.Add(Body);
		Fallback.CapsuleRadius = 50.f;
		Fallback.CapsuleHalfHeight = 50.f;
		Definition = &Fallback;
	}

	for (const FSAAppearancePart& Part : Definition->Parts)
	{
		if (!ShouldShow(Part, Context))
		{
			continue;
		}
		UStaticMeshComponent* Mesh = SAAssets::SpawnVisualPart(Owner, VisualRoot);
		if (!Mesh)
		{
			continue;
		}
		const FLinearColor Color = ResolveColor(Part, Context);
		UStaticMesh* AssetMesh = Part.MeshAsset.IsEmpty() ? nullptr : LoadObject<UStaticMesh>(nullptr, *Part.MeshAsset);
		const bool bKeepMaterials = AssetMesh && Part.bKeepAssetMaterials;
		if (AssetMesh)
		{
			Mesh->SetStaticMesh(AssetMesh);
			if (!bKeepMaterials)
			{
				SAAssets::ApplyColor(Mesh, Color);
			}
		}
		else
		{
			SAAssets::ApplyShape(Mesh, Part.Shape, Color);
		}
		Mesh->SetRelativeLocation(Part.Offset);
		Mesh->SetRelativeRotation(Part.Rotation);
		Mesh->SetRelativeScale3D(Part.Scale);
		// 원래 머티리얼을 유지하는 에셋은 색 플래시 대상에서 제외 (머티리얼을 덮어쓰지 않기 위해)
		if (!bKeepMaterials)
		{
			Built.Parts.Add(Mesh);
			Built.BaseColors.Add(Color);
		}
	}

	const float Scale = FMath::Max(0.3f, Context.BodyScale);
	VisualRoot->SetRelativeScale3D(FVector(Scale));
	Built.CapsuleRadius = Definition->CapsuleRadius * Scale;
	Built.CapsuleHalfHeight = FMath::Max(Built.CapsuleRadius, Definition->CapsuleHalfHeight * Scale);
	return Built;
}

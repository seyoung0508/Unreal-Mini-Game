#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypes.h"

class AActor;
class USceneComponent;
class UStaticMeshComponent;

struct FSAAppearanceContext
{
	ESAElement Element = ESAElement::Fire;
	ESARarity Rarity = ESARarity::R;
	ESATeam Team = ESATeam::Ally;
	bool bIsBoss = false;
	float BodyScale = 1.f;
};

struct FSABuiltAppearance
{
	TArray<UStaticMeshComponent*> Parts;
	TArray<FLinearColor> BaseColors;
	float CapsuleRadius = 45.f;
	float CapsuleHalfHeight = 80.f;
};

class UNREAL_MINI_GAME_API FSAAppearanceBuilder
{
public:
	static FSABuiltAppearance Build(AActor* Owner, USceneComponent* VisualRoot, const FSAAppearanceDefinition* Definition, const FSAAppearanceContext& Context);

	static FLinearColor ResolveColor(const FSAAppearancePart& Part, const FSAAppearanceContext& Context);
	static bool ShouldShow(const FSAAppearancePart& Part, const FSAAppearanceContext& Context);
};

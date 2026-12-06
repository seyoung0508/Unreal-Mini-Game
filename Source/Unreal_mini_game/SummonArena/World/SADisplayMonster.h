#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SATypes.h"
#include "SADisplayMonster.generated.h"

class USAWorldTextComponent;

UCLASS()
class UNREAL_MINI_GAME_API ASADisplayMonster : public AActor
{
	GENERATED_BODY()

public:
	ASADisplayMonster();

	void InitDisplay(const FSAMonsterDefinition& Definition, int32 Level, const FSAAppearanceDefinition* Appearance);
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> VisualRoot;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWorldTextComponent> NameTag;

	float Age = 0.f;
	float SpawnScale = 1.f;
};

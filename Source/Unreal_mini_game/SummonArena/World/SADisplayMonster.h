#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SATypes.h"
#include "SADisplayMonster.generated.h"

class USAWorldTextComponent;

/**
 * 로비/소환 연출용 "진열" 몬스터. 전투 로직(체력, AI, 충돌)이 전혀 없는 표시 전용 액터 (SRP).
 * 외형은 전투 유닛과 같은 FSAAppearanceBuilder 를 재사용한다.
 */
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

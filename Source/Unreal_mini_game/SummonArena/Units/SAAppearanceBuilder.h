#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Core/SATypes.h"

class AActor;
class USceneComponent;
class UStaticMeshComponent;

/** 외형 색/표시 결정에 필요한 유닛 정보 */
struct FSAAppearanceContext
{
	ESAElement Element = ESAElement::Fire;
	ESARarity Rarity = ESARarity::R;
	ESATeam Team = ESATeam::Ally;
	bool bIsBoss = false;
	float BodyScale = 1.f;
};

/** 조립 결과 (색 플래시 등에 사용할 부품과 원래 색) */
struct FSABuiltAppearance
{
	TArray<UStaticMeshComponent*> Parts;
	TArray<FLinearColor> BaseColors;
	float CapsuleRadius = 45.f;
	float CapsuleHalfHeight = 80.f;
};

/**
 * 외형 데이터(Appearances.json) -> 기본 도형 메시 컴포넌트 조립만 담당 (SRP).
 * 새 외형 = JSON 프리셋 추가 (코드 수정 없음, OCP).
 */
class UNREAL_MINI_GAME_API FSAAppearanceBuilder
{
public:
	/** VisualRoot 기준(발바닥 = 0) 으로 부품을 생성. Definition 이 없으면 기본 구체 1개 */
	static FSABuiltAppearance Build(AActor* Owner, USceneComponent* VisualRoot, const FSAAppearanceDefinition* Definition, const FSAAppearanceContext& Context);

	static FLinearColor ResolveColor(const FSAAppearancePart& Part, const FSAAppearanceContext& Context);
	static bool ShouldShow(const FSAAppearancePart& Part, const FSAAppearanceContext& Context);
};

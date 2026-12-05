#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/HitResult.h"
#include "SummonArena/Core/SATypes.h"
#include "SAItemPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;
class UPointLightComponent;
class USAWorldTextComponent;

DECLARE_DELEGATE_TwoParams(FSAOnItemCollected, const FSAItemDefinition& /*Item*/, AActor* /*Collector*/);

/**
 * 드롭 아이템의 "표시 + 획득 감지"만 담당 (SRP).
 * 효과 실행은 획득 콜백을 받은 쪽(BattleSession -> SkillExecutor)이 한다.
 * ISAItemCollector 를 구현한 액터(지휘관)만 주울 수 있다.
 */
UCLASS()
class UNREAL_MINI_GAME_API ASAItemPickup : public AActor
{
	GENERATED_BODY()

public:
	ASAItemPickup();

	void InitPickup(const FSAItemDefinition& InItem, FSAOnItemCollected InOnCollected);
	virtual void Tick(float DeltaSeconds) override;

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Trigger;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> Glow;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWorldTextComponent> Label;

	UPROPERTY() FSAItemDefinition Item;
	FSAOnItemCollected OnCollected;
	float Age = 0.f;
	bool bCollected = false;
};

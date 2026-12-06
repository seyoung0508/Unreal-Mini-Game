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

DECLARE_DELEGATE_TwoParams(FSAOnItemCollected, const FSAItemDefinition&, AActor*);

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

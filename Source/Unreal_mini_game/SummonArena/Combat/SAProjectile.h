#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/HitResult.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Combat/SACombatTypes.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SAProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;
class UProjectileMovementComponent;
class UPointLightComponent;

/** 원거리 기본 공격 / 투사체 스킬 / 지휘관 사격 공용 투사체 */
UCLASS()
class UNREAL_MINI_GAME_API ASAProjectile : public AActor
{
	GENERATED_BODY()

public:
	ASAProjectile();

	struct FLaunchParams
	{
		FVector From = FVector::ZeroVector;
		FVector Direction = FVector::ForwardVector;
		AActor* HomingTarget = nullptr;
		FSADamageRequest Damage;
		ESATeam OwnerTeam = ESATeam::Ally;
		float Speed = 1500.f;
		float Size = 1.f;
		TScriptInterface<ISAFxService> Fx;
	};

	static ASAProjectile* Launch(UWorld* World, const FLaunchParams& Params);

private:
	void Configure(const FLaunchParams& Params);

	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Collision;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UProjectileMovementComponent> Movement;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> Glow;
	UPROPERTY() TScriptInterface<ISAFxService> Fx;

	FSADamageRequest DamageRequest;
	ESATeam OwnerTeam = ESATeam::Ally;
	bool bConsumed = false;
};

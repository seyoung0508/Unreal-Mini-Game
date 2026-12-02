#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SAArenaBuilder.generated.h"

class UStaticMeshComponent;
class UDirectionalLightComponent;
class USkyLightComponent;
class USkyAtmosphereComponent;
class UExponentialHeightFogComponent;

/**
 * 맵 에셋 없이 코드로 생성하는 3D 전투장 + 스폰 포인트 제공(ISASpawnPointProvider).
 *   바닥/격자/벽(충돌)/기둥/진영 원판/스폰 마커, 태양광/스카이라이트/대기/안개
 * 좌표계: -X = 아군 진영, +X = 적 진영 (카메라는 +X 를 바라봄)
 */
UCLASS()
class UNREAL_MINI_GAME_API ASAArenaBuilder : public AActor, public ISASpawnPointProvider
{
	GENERATED_BODY()

public:
	ASAArenaBuilder();

	static constexpr float HalfSizeX = 2200.f;
	static constexpr float HalfSizeY = 1500.f;
	static constexpr float SpawnHeight = 200.f;

	// ISASpawnPointProvider
	virtual FTransform GetCommanderSpawn() const override;
	virtual FTransform GetAllySpawn(int32 SlotIndex) const override;
	virtual FTransform GetEnemySpawn(int32 SpawnIndex, FRandomStream& Rng) const override;
	virtual FTransform GetBossSpawn() const override;

protected:
	virtual void BeginPlay() override;

private:
	UStaticMeshComponent* MakeBlockingPart(FName Name);
	void BuildFloorAndWalls();
	void BuildDecorations();
	void BuildSpawnMarkers();

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Floor;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> Walls;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> GridLines;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> Columns;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> AllyZone;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> EnemyZone;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> SpawnMarkers;

	UPROPERTY(VisibleAnywhere) TObjectPtr<UDirectionalLightComponent> Sun;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USkyLightComponent> SkyLight;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USkyAtmosphereComponent> Atmosphere;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UExponentialHeightFogComponent> Fog;
};

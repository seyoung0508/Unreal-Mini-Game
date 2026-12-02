#include "SummonArena/World/SAArenaBuilder.h"
#include "SummonArena/Core/SAAssets.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"

namespace
{
	constexpr int32 GGridLinesPerAxis = 9;
	constexpr int32 GColumnCount = 10;

	const FVector GCommanderSpawn(-1350.f, 0.f, ASAArenaBuilder::SpawnHeight);
	const FVector GBossSpawn(1500.f, 0.f, ASAArenaBuilder::SpawnHeight + 60.f);
	constexpr float GAllyLineX = -900.f;
	constexpr float GAllySpacingY = 380.f;
	constexpr float GEnemyMinX = 1000.f;
	constexpr float GEnemyMaxX = 1500.f;
	constexpr float GEnemyHalfWidthY = 900.f;
}

ASAArenaBuilder::ASAArenaBuilder()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Floor = MakeBlockingPart(TEXT("Floor"));
	for (int32 Index = 0; Index < 4; ++Index)
	{
		Walls.Add(MakeBlockingPart(*FString::Printf(TEXT("Wall%d"), Index)));
	}
	for (int32 Index = 0; Index < GGridLinesPerAxis * 2; ++Index)
	{
		GridLines.Add(SAAssets::CreateVisualPart(this, Root, *FString::Printf(TEXT("Grid%d"), Index)));
	}
	for (int32 Index = 0; Index < GColumnCount; ++Index)
	{
		Columns.Add(SAAssets::CreateVisualPart(this, Root, *FString::Printf(TEXT("Column%d"), Index)));
	}
	AllyZone = SAAssets::CreateVisualPart(this, Root, TEXT("AllyZone"));
	EnemyZone = SAAssets::CreateVisualPart(this, Root, TEXT("EnemyZone"));
	for (int32 Index = 0; Index < 5; ++Index) // 지휘관 1 + 아군 3 + 보스 1
	{
		SpawnMarkers.Add(SAAssets::CreateVisualPart(this, Root, *FString::Printf(TEXT("SpawnMarker%d"), Index)));
	}

	Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
	Sun->SetupAttachment(Root);
	Sun->SetMobility(EComponentMobility::Movable);
	Sun->SetRelativeRotation(FRotator(-48.f, 35.f, 0.f));
	Sun->SetIntensity(8.f);
	Sun->SetAtmosphereSunLight(true);

	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
	SkyLight->SetupAttachment(Root);
	SkyLight->SetMobility(EComponentMobility::Movable);
	SkyLight->bRealTimeCapture = true;

	Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("Atmosphere"));
	Atmosphere->SetupAttachment(Root);

	Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Fog"));
	Fog->SetupAttachment(Root);
	Fog->SetFogDensity(0.01f);
}

UStaticMeshComponent* ASAArenaBuilder::MakeBlockingPart(FName Name)
{
	UStaticMeshComponent* Part = SAAssets::CreateVisualPart(this, Root, Name);
	Part->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	Part->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	return Part;
}

void ASAArenaBuilder::BeginPlay()
{
	Super::BeginPlay();
	BuildFloorAndWalls();
	BuildDecorations();
	BuildSpawnMarkers();
}

void ASAArenaBuilder::BuildFloorAndWalls()
{
	// 바닥: 큐브(100cm) 를 늘려 윗면이 Z=0 이 되도록
	SAAssets::ApplyShape(Floor, ESAShape::Cube, FLinearColor(0.07f, 0.09f, 0.15f));
	Floor->SetRelativeScale3D(FVector(HalfSizeX / 50.f + 6.f, HalfSizeY / 50.f + 6.f, 1.f));
	Floor->SetRelativeLocation(FVector(0.f, 0.f, -50.f));

	const FLinearColor WallColor(0.22f, 0.28f, 0.45f);
	constexpr float WallHeight = 120.f;
	const FVector Locations[] = {
		FVector(0.f, HalfSizeY + 50.f, WallHeight * 0.5f), FVector(0.f, -HalfSizeY - 50.f, WallHeight * 0.5f),
		FVector(HalfSizeX + 50.f, 0.f, WallHeight * 0.5f), FVector(-HalfSizeX - 50.f, 0.f, WallHeight * 0.5f) };
	const FVector Scales[] = {
		FVector(HalfSizeX / 50.f + 2.f, 1.f, WallHeight / 100.f), FVector(HalfSizeX / 50.f + 2.f, 1.f, WallHeight / 100.f),
		FVector(1.f, HalfSizeY / 50.f, WallHeight / 100.f), FVector(1.f, HalfSizeY / 50.f, WallHeight / 100.f) };
	for (int32 Index = 0; Index < Walls.Num(); ++Index)
	{
		SAAssets::ApplyShape(Walls[Index], ESAShape::Cube, WallColor);
		Walls[Index]->SetRelativeLocation(Locations[Index]);
		Walls[Index]->SetRelativeScale3D(Scales[Index]);
	}
}

void ASAArenaBuilder::BuildDecorations()
{
	const FLinearColor GridColor(0.12f, 0.2f, 0.35f);
	for (int32 Index = 0; Index < GGridLinesPerAxis; ++Index)
	{
		const float Alpha = (Index + 1.f) / (GGridLinesPerAxis + 1.f);
		UStaticMeshComponent* LineX = GridLines[Index];
		SAAssets::ApplyShape(LineX, ESAShape::Cube, GridColor);
		LineX->SetRelativeLocation(FVector(FMath::Lerp(-HalfSizeX, HalfSizeX, Alpha), 0.f, 1.f));
		LineX->SetRelativeScale3D(FVector(0.06f, HalfSizeY / 50.f, 0.02f));

		UStaticMeshComponent* LineY = GridLines[Index + GGridLinesPerAxis];
		SAAssets::ApplyShape(LineY, ESAShape::Cube, GridColor);
		LineY->SetRelativeLocation(FVector(0.f, FMath::Lerp(-HalfSizeY, HalfSizeY, Alpha), 1.f));
		LineY->SetRelativeScale3D(FVector(HalfSizeX / 50.f, 0.06f, 0.02f));
	}

	constexpr int32 PerSide = GColumnCount / 2;
	for (int32 Index = 0; Index < Columns.Num(); ++Index)
	{
		const bool bTopSide = Index < PerSide;
		const int32 Slot = Index % PerSide;
		const float X = FMath::Lerp(-HalfSizeX, HalfSizeX, Slot / (PerSide - 1.f));
		const float Y = (bTopSide ? 1.f : -1.f) * (HalfSizeY + 260.f);
		SAAssets::ApplyShape(Columns[Index], ESAShape::Cylinder, FLinearColor(0.75f, 0.78f, 0.88f));
		Columns[Index]->SetRelativeLocation(FVector(X, Y, 250.f));
		Columns[Index]->SetRelativeScale3D(FVector(0.8f, 0.8f, 5.f));
	}

	SAAssets::ApplyShape(AllyZone, ESAShape::Cylinder, FLinearColor(0.1f, 0.35f, 0.8f));
	AllyZone->SetRelativeLocation(FVector(-1050.f, 0.f, 1.f));
	AllyZone->SetRelativeScale3D(FVector(9.f, 9.f, 0.02f));
	SAAssets::ApplyShape(EnemyZone, ESAShape::Cylinder, FLinearColor(0.6f, 0.08f, 0.1f));
	EnemyZone->SetRelativeLocation(FVector(1250.f, 0.f, 1.f));
	EnemyZone->SetRelativeScale3D(FVector(9.f, 9.f, 0.02f));
}

void ASAArenaBuilder::BuildSpawnMarkers()
{
	TArray<FVector> Points;
	Points.Add(GCommanderSpawn);
	for (int32 Slot = 0; Slot < 3; ++Slot)
	{
		Points.Add(GetAllySpawn(Slot).GetLocation());
	}
	Points.Add(GBossSpawn);

	for (int32 Index = 0; Index < SpawnMarkers.Num() && Index < Points.Num(); ++Index)
	{
		const bool bEnemySide = Points[Index].X > 0.f;
		const FLinearColor Color = Index == 0 ? FLinearColor(0.4f, 0.9f, 1.f) : (bEnemySide ? FLinearColor(1.f, 0.2f, 0.2f) : FLinearColor(0.3f, 0.6f, 1.f));
		SAAssets::ApplyShape(SpawnMarkers[Index], ESAShape::Cylinder, Color);
		SpawnMarkers[Index]->SetRelativeLocation(FVector(Points[Index].X, Points[Index].Y, 2.f));
		SpawnMarkers[Index]->SetRelativeScale3D(FVector(1.4f, 1.4f, 0.03f));
		SpawnMarkers[Index]->SetCastShadow(false);
	}
}

FTransform ASAArenaBuilder::GetCommanderSpawn() const
{
	return FTransform(FRotator::ZeroRotator, GCommanderSpawn);
}

FTransform ASAArenaBuilder::GetAllySpawn(int32 SlotIndex) const
{
	const float Y = (FMath::Clamp(SlotIndex, 0, 2) - 1) * GAllySpacingY;
	return FTransform(FRotator::ZeroRotator, FVector(GAllyLineX, Y, SpawnHeight));
}

FTransform ASAArenaBuilder::GetEnemySpawn(int32 SpawnIndex, FRandomStream& Rng) const
{
	const FVector Location(Rng.FRandRange(GEnemyMinX, GEnemyMaxX), Rng.FRandRange(-GEnemyHalfWidthY, GEnemyHalfWidthY), SpawnHeight);
	return FTransform(FRotator(0.f, 180.f, 0.f), Location);
}

FTransform ASAArenaBuilder::GetBossSpawn() const
{
	return FTransform(FRotator(0.f, 180.f, 0.f), GBossSpawn);
}

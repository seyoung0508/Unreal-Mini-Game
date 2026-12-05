#include "SummonArena/World/SALobbyStage.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/World/SADisplayMonster.h"
#include "SummonArena/Core/SAAssets.h"
#include "SummonArena/Data/SAAppearanceCatalog.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

const FVector ASALobbyStage::StageOrigin(0.f, 8000.f, 0.f);

namespace
{
	constexpr int32 GLobbyPillarCount = 6;
	constexpr float GLobbyPillarRadius = 430.f;
	const FVector GLobbyCameraOffset(-780.f, 0.f, 280.f);
	const FVector GLobbyLookAtOffset(0.f, 0.f, 110.f);
	constexpr float GRevealDelay = 1.3f;
	constexpr float GFinishDelay = 2.9f;
}

ASALobbyStage::ASALobbyStage()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Platform = SAAssets::CreateVisualPart(this, Root, TEXT("Platform"));
	Platform->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	Platform->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	AltarBase = SAAssets::CreateVisualPart(this, Root, TEXT("AltarBase"));
	AltarRing = SAAssets::CreateVisualPart(this, Root, TEXT("AltarRing"));
	for (int32 Index = 0; Index < GLobbyPillarCount; ++Index)
	{
		Pillars.Add(SAAssets::CreateVisualPart(this, Root, *FString::Printf(TEXT("Pillar%d"), Index)));
		PillarOrbs.Add(SAAssets::CreateVisualPart(this, Root, *FString::Printf(TEXT("PillarOrb%d"), Index)));
	}

	AltarLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("AltarLight"));
	AltarLight->SetupAttachment(Root);
	AltarLight->SetRelativeLocation(FVector(0.f, 0.f, 320.f));
	AltarLight->SetIntensityUnits(ELightUnits::Candelas);
	AltarLight->SetIntensity(60.f);
	AltarLight->SetAttenuationRadius(1500.f);
	AltarLight->SetLightColor(FLinearColor(0.55f, 0.75f, 1.f));
}

void ASALobbyStage::Configure(const USAMonsterCatalog* InMonsters, const USAAppearanceCatalog* InAppearances,
	TScriptInterface<ISAFxService> InFx, TScriptInterface<ISAFloatingTextService> InText)
{
	Monsters = InMonsters;
	Appearances = InAppearances;
	Fx = InFx;
	Text = InText;
}

void ASALobbyStage::BeginPlay()
{
	Super::BeginPlay();

	SAAssets::ApplyShape(Platform, ESAShape::Cylinder, FLinearColor(0.06f, 0.07f, 0.13f));
	Platform->SetRelativeScale3D(FVector(30.f, 30.f, 1.f));
	Platform->SetRelativeLocation(FVector(0.f, 0.f, -50.f));

	SAAssets::ApplyShape(AltarBase, ESAShape::Cylinder, FLinearColor(0.2f, 0.18f, 0.32f));
	AltarBase->SetRelativeScale3D(FVector(7.f, 7.f, 0.08f));
	AltarBase->SetRelativeLocation(FVector(0.f, 0.f, 3.f));

	SAAssets::ApplyShape(AltarRing, ESAShape::Cylinder, FLinearColor(0.35f, 0.8f, 1.f));
	AltarRing->SetRelativeScale3D(FVector(7.6f, 7.6f, 0.04f));
	AltarRing->SetRelativeLocation(FVector(0.f, 0.f, 1.f));

	for (int32 Index = 0; Index < GLobbyPillarCount; ++Index)
	{
		const float Angle = (2.f * UE_PI * Index) / GLobbyPillarCount + UE_PI / GLobbyPillarCount;
		const FVector Base(FMath::Cos(Angle) * GLobbyPillarRadius, FMath::Sin(Angle) * GLobbyPillarRadius, 0.f);
		SAAssets::ApplyShape(Pillars[Index], ESAShape::Cylinder, FLinearColor(0.85f, 0.86f, 0.95f));
		Pillars[Index]->SetRelativeScale3D(FVector(0.3f, 0.3f, 2.2f));
		Pillars[Index]->SetRelativeLocation(Base + FVector(0.f, 0.f, 110.f));

		SAAssets::ApplyShape(PillarOrbs[Index], ESAShape::Sphere, FLinearColor(0.4f, 0.85f, 1.f));
		PillarOrbs[Index]->SetRelativeScale3D(FVector(0.4f));
		PillarOrbs[Index]->SetRelativeLocation(Base + FVector(0.f, 0.f, 250.f));
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector CameraLocation = GetActorLocation() + GLobbyCameraOffset;
	const FRotator LookRotation = (GetActorLocation() + GLobbyLookAtOffset - CameraLocation).Rotation();
	LobbyCamera = GetWorld()->SpawnActor<ACameraActor>(ACameraActor::StaticClass(), CameraLocation, LookRotation, Params);
	if (LobbyCamera)
	{
		LobbyCamera->GetCameraComponent()->SetFieldOfView(60.f);
		LobbyCamera->GetCameraComponent()->bConstrainAspectRatio = false;
	}
}

void ASALobbyStage::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age += DeltaSeconds;

	for (int32 Index = 0; Index < PillarOrbs.Num(); ++Index)
	{
		FVector Location = PillarOrbs[Index]->GetRelativeLocation();
		Location.Z = 250.f + 12.f * FMath::Sin(Age * 2.f + Index);
		PillarOrbs[Index]->SetRelativeLocation(Location);
	}

	// 기본은 숨쉬는 하늘색 조명, 소환 중에는 등급색으로 강하게 빛나다 서서히 원래대로
	LightBoost = FMath::Max(0.f, LightBoost - DeltaSeconds * 0.6f);
	const FLinearColor BaseColor(0.55f, 0.75f, 1.f);
	AltarLight->SetLightColor(FMath::Lerp(BaseColor, LightBoostColor, FMath::Clamp(LightBoost, 0.f, 1.f)));
	AltarLight->SetIntensity(55.f + 15.f * FMath::Sin(Age * 1.5f) + 250.f * LightBoost);
	AltarRing->SetRelativeRotation(FRotator(0.f, Age * 20.f, 0.f));
}

void ASALobbyStage::ActivateCamera(APlayerController* PlayerController, float BlendTime)
{
	if (PlayerController && LobbyCamera)
	{
		PlayerController->SetViewTargetWithBlend(LobbyCamera, BlendTime);
	}
}

ASADisplayMonster* ASALobbyStage::SpawnDisplay(FName MonsterId, int32 Level, const FVector& LocalOffset)
{
	const USAMonsterCatalog* MonsterCatalog = Monsters.Get();
	const FSAMonsterDefinition* Definition = MonsterCatalog ? MonsterCatalog->FindMonster(MonsterId) : nullptr;
	if (!Definition)
	{
		return nullptr;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FRotator FacingCamera(0.f, 180.f, 0.f);
	ASADisplayMonster* Display = GetWorld()->SpawnActor<ASADisplayMonster>(ASADisplayMonster::StaticClass(), GetActorLocation() + LocalOffset, FacingCamera, Params);
	if (Display)
	{
		const USAAppearanceCatalog* AppearanceCatalog = Appearances.Get();
		Display->InitDisplay(*Definition, Level, AppearanceCatalog ? AppearanceCatalog->FindAppearance(Definition->AppearanceId) : nullptr);
		DisplayMonsters.Add(Display);
	}
	return Display;
}

void ASALobbyStage::ClearDisplay()
{
	GetWorldTimerManager().ClearTimer(RevealTimer);
	GetWorldTimerManager().ClearTimer(FinishTimer);
	for (const TObjectPtr<ASADisplayMonster>& Display : DisplayMonsters)
	{
		if (IsValid(Display))
		{
			Display->Destroy();
		}
	}
	DisplayMonsters.Reset();
}

void ASALobbyStage::ShowFormation(const TArray<FSAOwnedMonster>& Members)
{
	ClearDisplay();
	const int32 Count = Members.Num();
	for (int32 Index = 0; Index < Count; ++Index)
	{
		const float Y = (Index - (Count - 1) * 0.5f) * 280.f;
		SpawnDisplay(Members[Index].Id, Members[Index].Level, FVector(0.f, Y, 8.f));
	}
}

void ASALobbyStage::PlayFx(ESAFxPreset Preset, const FVector& LocalOffset, const FLinearColor& Color, float Scale) const
{
	if (ISAFxService* FxService = Fx.GetInterface())
	{
		FSAFxRequest Request;
		Request.Preset = Preset;
		Request.Location = GetActorLocation() + LocalOffset;
		Request.Color = Color;
		Request.Scale = Scale;
		FxService->PlayFx(Request);
	}
}

void ASALobbyStage::PlaySummonPresentation(const TArray<FSAGachaResult>& Results, FSimpleDelegate OnFinished)
{
	ClearDisplay();
	if (Results.Num() == 0)
	{
		OnFinished.ExecuteIfBound();
		return;
	}

	// 1) 결과 중 최고 등급 -> 빛기둥/조명 색 (블루 아카이브·니케식 "색으로 미리 알려주기")
	const FSAGachaResult* Best = &Results[0];
	for (const FSAGachaResult& Result : Results)
	{
		if (Result.Rarity > Best->Rarity)
		{
			Best = &Result;
		}
	}
	const FLinearColor BestColor = SAStyle::RarityColor(Best->Rarity);
	const float PillarScale = Best->Rarity == ESARarity::SSR ? 1.6f : (Best->Rarity == ESARarity::SR ? 1.2f : 0.9f);
	PlayFx(ESAFxPreset::SummonPillar, FVector::ZeroVector, BestColor, PillarScale);
	PlayFx(ESAFxPreset::Shockwave, FVector::ZeroVector, BestColor, 6.5f);
	LightBoost = 1.f;
	LightBoostColor = BestColor;

	// 2) 다연차: 제단 둘레에 결과별 등급색 폭발
	if (Results.Num() > 1)
	{
		for (int32 Index = 0; Index < Results.Num(); ++Index)
		{
			const float Angle = (2.f * UE_PI * Index) / Results.Num();
			PlayFx(ESAFxPreset::Burst, FVector(FMath::Cos(Angle) * 330.f, FMath::Sin(Angle) * 330.f, 60.f), SAStyle::RarityColor(Results[Index].Rarity), 1.4f);
		}
	}

	// 3) 최고 등급 몬스터 등장 -> 4) 완료 콜백 (결과 화면 표시)
	const FName RevealId = Best->Id;
	const int32 RevealLevel = Best->LevelAfter;
	const ESARarity RevealRarity = Best->Rarity;
	GetWorldTimerManager().SetTimer(RevealTimer, FTimerDelegate::CreateWeakLambda(this, [this, RevealId, RevealLevel, RevealRarity, BestColor]()
	{
		SpawnDisplay(RevealId, RevealLevel, FVector(0.f, 0.f, 8.f));
		PlayFx(ESAFxPreset::Burst, FVector(0.f, 0.f, 100.f), BestColor, 4.f);
		if (ISAFloatingTextService* TextService = Text.GetInterface())
		{
			const USAMonsterCatalog* MonsterCatalog = Monsters.Get();
			const FSAMonsterDefinition* Definition = MonsterCatalog ? MonsterCatalog->FindMonster(RevealId) : nullptr;
			FSAFloatingTextRequest Request;
			Request.Text = FString::Printf(TEXT("%s  %s"), *SAText::Rarity(RevealRarity), Definition ? *Definition->Name : TEXT(""));
			Request.Location = GetActorLocation() + FVector(0.f, 0.f, 340.f);
			Request.Color = BestColor;
			Request.Scale = 2.2f;
			Request.Lifetime = 1.6f;
			TextService->ShowText(Request);
		}
	}), GRevealDelay, false);

	GetWorldTimerManager().SetTimer(FinishTimer, FTimerDelegate::CreateWeakLambda(this, [OnFinished]()
	{
		OnFinished.ExecuteIfBound();
	}), GFinishDelay, false);
}

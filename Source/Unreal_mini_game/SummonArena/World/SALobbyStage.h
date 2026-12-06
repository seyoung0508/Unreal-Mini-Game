#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/Core/SATypes.h"
#include "SALobbyStage.generated.h"

class ACameraActor;
class APlayerController;
class ASADisplayMonster;
class UStaticMeshComponent;
class UPointLightComponent;
class USAMonsterCatalog;
class USAAppearanceCatalog;

UCLASS()
class UNREAL_MINI_GAME_API ASALobbyStage : public AActor
{
	GENERATED_BODY()

public:
	ASALobbyStage();

	static const FVector StageOrigin;

	void Configure(const USAMonsterCatalog* InMonsters, const USAAppearanceCatalog* InAppearances,
		TScriptInterface<ISAFxService> InFx, TScriptInterface<ISAFloatingTextService> InText);

	void ActivateCamera(APlayerController* PlayerController, float BlendTime = 0.5f);
	void ShowFormation(const TArray<FSAOwnedMonster>& Members);
	void PlaySummonPresentation(const TArray<FSAGachaResult>& Results, FSimpleDelegate OnFinished);
	void ClearDisplay();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	ASADisplayMonster* SpawnDisplay(FName MonsterId, int32 Level, const FVector& LocalOffset);
	void PlayFx(ESAFxPreset Preset, const FVector& LocalOffset, const FLinearColor& Color, float Scale) const;

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Platform;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> AltarBase;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> AltarRing;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> Pillars;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> PillarOrbs;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> AltarLight;

	UPROPERTY() TObjectPtr<ACameraActor> LobbyCamera;
	UPROPERTY() TArray<TObjectPtr<ASADisplayMonster>> DisplayMonsters;
	UPROPERTY() TScriptInterface<ISAFxService> Fx;
	UPROPERTY() TScriptInterface<ISAFloatingTextService> Text;

	TWeakObjectPtr<const USAMonsterCatalog> Monsters;
	TWeakObjectPtr<const USAAppearanceCatalog> Appearances;
	FTimerHandle RevealTimer;
	FTimerHandle FinishTimer;
	float Age = 0.f;
	float LightBoost = 0.f;
	FLinearColor LightBoostColor = FLinearColor::White;
};

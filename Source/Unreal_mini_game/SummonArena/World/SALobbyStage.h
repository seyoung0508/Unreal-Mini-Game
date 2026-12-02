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

/**
 * 로비 연출 담당 (게임 규칙은 모름, SRP)
 *  - 소환 제단(원판, 링, 기둥, 떠다니는 오브, 숨쉬는 조명)과 로비 카메라
 *  - 현재 편성 몬스터 진열
 *  - 가챠 연출: 결과 중 "최고 등급 색"의 빛기둥 -> 둘레 폭발 -> 최고 등급 몬스터 등장 -> 완료 콜백
 * 전투 아레나와 겹치지 않도록 떨어진 위치(StageOrigin)에 배치된다.
 */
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

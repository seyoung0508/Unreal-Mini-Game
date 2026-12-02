#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Combat/SACombatTypes.h"

class USAHealthComponent;
class USAStatsComponent;
class USADamageFormula;
class USAHitFlashComponent;
class ISAFloatingTextService;

/** 피격 처리에 필요한 협력 객체 (유닛과 지휘관이 같은 처리 순서를 공유) */
struct FSADamageReceiver
{
	USAHealthComponent* Health = nullptr;
	USAStatsComponent* Stats = nullptr;
	const USADamageFormula* Formula = nullptr;
	USAHitFlashComponent* HitFlash = nullptr;
	ISAFloatingTextService* Text = nullptr;
	FVector NumberLocation = FVector::ZeroVector;
};

/**
 * 피격/회복 처리 순서만 담당 (공식 계산 -> 체력 감소 -> 숫자/플래시 피드백).
 * 유닛과 지휘관에 중복 코드가 생기지 않도록 분리 (SRP, DRY).
 */
class UNREAL_MINI_GAME_API FSADamagePipeline
{
public:
	static FSADamageResult ReceiveDamage(const FSADamageRequest& Request, const FSADamageReceiver& Receiver);
	static float ReceiveHeal(float Amount, const FSADamageReceiver& Receiver);

	/** 데미지 숫자 색: 흰색(보통) / 노랑(유리 상성) / 회색(불리) / 주황빨강+"!"(치명타) */
	static FLinearColor GetDamageNumberColor(const FSADamageResult& Result);
};

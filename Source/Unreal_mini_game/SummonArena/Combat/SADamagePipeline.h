#pragma once

#include "CoreMinimal.h"
#include "SummonArena/Combat/SACombatTypes.h"

class USAHealthComponent;
class USAStatsComponent;
class USADamageFormula;
class USAHitFlashComponent;
class ISAFloatingTextService;

struct FSADamageReceiver
{
	USAHealthComponent* Health = nullptr;
	USAStatsComponent* Stats = nullptr;
	const USADamageFormula* Formula = nullptr;
	USAHitFlashComponent* HitFlash = nullptr;
	ISAFloatingTextService* Text = nullptr;
	FVector NumberLocation = FVector::ZeroVector;
};

class UNREAL_MINI_GAME_API FSADamagePipeline
{
public:
	static FSADamageResult ReceiveDamage(const FSADamageRequest& Request, const FSADamageReceiver& Receiver);
	static float ReceiveHeal(float Amount, const FSADamageReceiver& Receiver);

	static FLinearColor GetDamageNumberColor(const FSADamageResult& Result);
};

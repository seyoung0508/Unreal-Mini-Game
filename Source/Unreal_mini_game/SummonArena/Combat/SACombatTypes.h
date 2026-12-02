#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SATypes.h"

/** 공격자가 만드는 "공격 요청" (방어 계산 전) */
struct FSADamageRequest
{
	TWeakObjectPtr<AActor> Instigator;
	float BaseDamage = 0.f;
	ESAElement Element = ESAElement::Fire;
	float CritChance = 0.f;
	bool bIsSkill = false;
};

/** 피격자가 제공하는 "방어 정보" */
struct FSADefenseInfo
{
	float Defense = 0.f;
	ESAElement Element = ESAElement::Fire;
};

/** 데미지 공식의 결과 */
struct FSADamageResult
{
	float Amount = 0.f;
	bool bCritical = false;
	float ElementMultiplier = 1.f;
	bool bApplied = false;
};

/** 이펙트 재생 요청 */
struct FSAFxRequest
{
	ESAFxPreset Preset = ESAFxPreset::Burst;
	FVector Location = FVector::ZeroVector;
	FLinearColor Color = FLinearColor::White;
	float Scale = 1.f;
};

/** 떠오르는 월드 텍스트 요청 */
struct FSAFloatingTextRequest
{
	FString Text;
	FVector Location = FVector::ZeroVector;
	FLinearColor Color = FLinearColor::White;
	float Scale = 1.f;
	float Lifetime = 1.f;
};

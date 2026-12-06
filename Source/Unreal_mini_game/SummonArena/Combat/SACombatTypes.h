#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SummonArena/Core/SATypes.h"

struct FSADamageRequest
{
	TWeakObjectPtr<AActor> Instigator;
	float BaseDamage = 0.f;
	ESAElement Element = ESAElement::Fire;
	float CritChance = 0.f;
	bool bIsSkill = false;
};

struct FSADefenseInfo
{
	float Defense = 0.f;
	ESAElement Element = ESAElement::Fire;
};

struct FSADamageResult
{
	float Amount = 0.f;
	bool bCritical = false;
	float ElementMultiplier = 1.f;
	bool bApplied = false;
};

struct FSAFxRequest
{
	ESAFxPreset Preset = ESAFxPreset::Burst;
	FVector Location = FVector::ZeroVector;
	FLinearColor Color = FLinearColor::White;
	float Scale = 1.f;
};

struct FSAFloatingTextRequest
{
	FString Text;
	FVector Location = FVector::ZeroVector;
	FLinearColor Color = FLinearColor::White;
	float Scale = 1.f;
	float Lifetime = 1.f;
};

#include "SummonArena/Combat/SADamagePipeline.h"
#include "SummonArena/Combat/SADamageFormula.h"
#include "SummonArena/Combat/SAHealthComponent.h"
#include "SummonArena/Combat/SAStatsComponent.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/Units/SAHitFlashComponent.h"

FLinearColor FSADamagePipeline::GetDamageNumberColor(const FSADamageResult& Result)
{
	if (Result.bCritical)
	{
		return FLinearColor(1.f, 0.3f, 0.15f);
	}
	if (Result.ElementMultiplier > 1.f)
	{
		return FLinearColor(1.f, 0.85f, 0.2f);
	}
	if (Result.ElementMultiplier < 1.f)
	{
		return FLinearColor(0.6f, 0.6f, 0.65f);
	}
	return FLinearColor::White;
}

FSADamageResult FSADamagePipeline::ReceiveDamage(const FSADamageRequest& Request, const FSADamageReceiver& Receiver)
{
	FSADamageResult Result;
	if (!Receiver.Health || !Receiver.Health->IsAlive())
	{
		return Result;
	}

	FSADefenseInfo Defense;
	if (Receiver.Stats)
	{
		Defense.Defense = Receiver.Stats->GetDefense();
		Defense.Element = Receiver.Stats->GetElement();
	}

	if (Receiver.Formula)
	{
		Result = Receiver.Formula->Calculate(Request, Defense);
	}
	else
	{
		Result.Amount = FMath::Max(1.f, Request.BaseDamage);
		Result.bApplied = true;
	}
	Receiver.Health->ApplyDamage(Result.Amount);

	if (Receiver.Text)
	{
		FSAFloatingTextRequest Number;
		Number.Text = FString::FromInt(FMath::RoundToInt(Result.Amount)) + (Result.bCritical ? TEXT("!") : TEXT(""));
		Number.Location = Receiver.NumberLocation;
		Number.Color = GetDamageNumberColor(Result);
		Number.Scale = Result.bCritical ? 1.5f : 1.f;
		Number.Lifetime = 0.9f;
		Receiver.Text->ShowText(Number);
	}
	if (Receiver.HitFlash)
	{
		Receiver.HitFlash->Flash(FLinearColor::White, 0.15f, 0.15f);
	}
	return Result;
}

float FSADamagePipeline::ReceiveHeal(float Amount, const FSADamageReceiver& Receiver)
{
	if (!Receiver.Health)
	{
		return 0.f;
	}
	const float Healed = Receiver.Health->ApplyHeal(Amount);
	if (Healed > 0.f)
	{
		if (Receiver.Text)
		{
			FSAFloatingTextRequest Number;
			Number.Text = FString::Printf(TEXT("+%d"), FMath::RoundToInt(Healed));
			Number.Location = Receiver.NumberLocation;
			Number.Color = FLinearColor(0.3f, 1.f, 0.45f);
			Number.Scale = 1.1f;
			Number.Lifetime = 0.9f;
			Receiver.Text->ShowText(Number);
		}
		if (Receiver.HitFlash)
		{
			Receiver.HitFlash->Flash(FLinearColor(0.3f, 1.f, 0.45f), 0.3f, 0.05f);
		}
	}
	return Healed;
}

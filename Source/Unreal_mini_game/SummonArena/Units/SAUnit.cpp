#include "SummonArena/Units/SAUnit.h"
#include "SummonArena/Units/SAAppearanceBuilder.h"
#include "SummonArena/Units/SAHitFlashComponent.h"
#include "SummonArena/Units/SAUnitBrainComponent.h"
#include "SummonArena/Units/SAWorldHealthBarComponent.h"
#include "SummonArena/Combat/SADamageFormula.h"
#include "SummonArena/Combat/SADamagePipeline.h"
#include "SummonArena/Combat/SAHealthComponent.h"
#include "SummonArena/Combat/SAStatsComponent.h"
#include "SummonArena/FX/SACameraFacing.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ASAUnit::ASAUnit()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AAIController::StaticClass();
	bUseControllerRotationYaw = false;

	GetCapsuleComponent()->InitCapsuleSize(45.f, 80.f);
	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = true;
	Move->RotationRate = FRotator(0.f, 600.f, 0.f);
	Move->MaxWalkSpeed = 350.f;

	Health = CreateDefaultSubobject<USAHealthComponent>(TEXT("Health"));
	Stats = CreateDefaultSubobject<USAStatsComponent>(TEXT("Stats"));
	Brain = CreateDefaultSubobject<USAUnitBrainComponent>(TEXT("Brain"));
	HitFlash = CreateDefaultSubobject<USAHitFlashComponent>(TEXT("HitFlash"));

	VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
	VisualRoot->SetupAttachment(GetCapsuleComponent());
	VisualRoot->SetRelativeLocation(FVector(0.f, 0.f, -80.f));

	HealthBar = CreateDefaultSubobject<USAWorldHealthBarComponent>(TEXT("HealthBar"));
	HealthBar->SetupAttachment(GetCapsuleComponent());
	HealthBar->SetRelativeLocation(FVector(0.f, 0.f, 110.f));

	NameTag = CreateDefaultSubobject<UTextRenderComponent>(TEXT("NameTag"));
	NameTag->SetupAttachment(GetCapsuleComponent());
	NameTag->SetRelativeLocation(FVector(0.f, 0.f, 135.f));
	NameTag->SetHorizontalAlignment(EHTA_Center);
	NameTag->SetVerticalAlignment(EVRTA_TextCenter);
	NameTag->SetWorldSize(22.f);
	NameTag->SetCastShadow(false);
}

void ASAUnit::BeginPlay()
{
	Super::BeginPlay();
	Health->OnHealthChanged.AddUObject(this, &ASAUnit::HandleHealthChanged);
	Health->OnDeath.AddUObject(this, &ASAUnit::HandleDeath);
}

void ASAUnit::InitializeUnit(const FSAUnitSetup& Setup)
{
	Definition = Setup.Definition;
	Level = FMath::Max(1, Setup.Level);
	Team = Setup.Team;
	Formula = Setup.Formula;
	Fx = Setup.Fx;
	Text = Setup.Text;
	bHasSkill = Setup.Skill != nullptr;
	if (Setup.Skill)
	{
		SkillDefinition = *Setup.Skill;
	}

	// 능력치
	const FSAStatBlock Scaled = Definition.Stats.ScaledForLevel(Level, Setup.StatGrowthPerLevel);
	Stats->SetBaseStats(Scaled, Definition.Element);
	Health->InitHealth(Scaled.MaxHealth);
	GetCharacterMovement()->MaxWalkSpeed = Scaled.MoveSpeed;

	// 외형 (데이터 -> 도형 조립)
	FSAAppearanceContext AppearanceContext;
	AppearanceContext.Element = Definition.Element;
	AppearanceContext.Rarity = Definition.Rarity;
	AppearanceContext.Team = Team;
	AppearanceContext.bIsBoss = Setup.bIsBoss;
	AppearanceContext.BodyScale = Definition.BodyScale;
	const FSABuiltAppearance Built = FSAAppearanceBuilder::Build(this, VisualRoot, Setup.Appearance, AppearanceContext);
	VisualScale = FMath::Max(0.3f, Definition.BodyScale);
	CapsuleHalfHeight = Built.CapsuleHalfHeight;
	GetCapsuleComponent()->SetCapsuleSize(Built.CapsuleRadius, Built.CapsuleHalfHeight);
	VisualRoot->SetRelativeLocation(FVector(0.f, 0.f, -Built.CapsuleHalfHeight));
	HealthBar->SetRelativeLocation(FVector(0.f, 0.f, Built.CapsuleHalfHeight + 30.f));
	NameTag->SetRelativeLocation(FVector(0.f, 0.f, Built.CapsuleHalfHeight + 55.f));
	HitFlash->RegisterParts(Built.Parts, Built.BaseColors, VisualRoot, VisualScale);

	// 표시
	const FString Label = FString::Printf(TEXT("%s%s Lv.%d"), Setup.bIsBoss ? TEXT("[BOSS] ") : TEXT(""), *Definition.Name, Level);
	NameTag->SetText(FText::FromString(Label));
	const FLinearColor LabelColor = Team == ESATeam::Enemy ? FLinearColor(1.f, 0.45f, 0.4f) : SAStyle::RarityColor(Definition.Rarity);
	NameTag->SetTextRenderColor(LabelColor.ToFColor(true));
	HealthBar->SetFillColor(Team == ESATeam::Ally ? FLinearColor(0.2f, 0.9f, 0.35f) : FLinearColor(0.95f, 0.2f, 0.2f));
	HealthBar->SetPercent(1.f);

	// AI
	USAUnitBrainComponent::FSetup BrainSetup;
	BrainSetup.Combatants = Setup.Combatants;
	BrainSetup.Fx = Setup.Fx;
	BrainSetup.TargetSelector = Setup.TargetSelector;
	BrainSetup.AttackBehavior = Setup.AttackBehavior;
	BrainSetup.Team = Team;
	Brain->Setup(BrainSetup);
	SetCombatEnabled(Setup.bEnableCombat);
}

void ASAUnit::SetCombatEnabled(bool bEnabled)
{
	Brain->SetBrainEnabled(bEnabled && IsAlive());
	if (!bEnabled)
	{
		GetCharacterMovement()->StopMovementImmediately();
	}
}

bool ASAUnit::IsAlive() const
{
	return Health && Health->IsAlive();
}

float ASAUnit::GetHealthPercent() const
{
	return Health ? Health->GetPercent() : 0.f;
}

float ASAUnit::GetMaxHealth() const
{
	return Health ? Health->GetMax() : 0.f;
}

FVector ASAUnit::GetNumberLocation() const
{
	return GetActorLocation() + FVector(0.f, 0.f, CapsuleHalfHeight + 40.f);
}

FSADamageResult ASAUnit::ReceiveDamage(const FSADamageRequest& Request)
{
	FSADamageReceiver Receiver;
	Receiver.Health = Health;
	Receiver.Stats = Stats;
	Receiver.Formula = Formula;
	Receiver.HitFlash = HitFlash;
	Receiver.Text = Text.GetInterface();
	Receiver.NumberLocation = GetNumberLocation();
	return FSADamagePipeline::ReceiveDamage(Request, Receiver);
}

float ASAUnit::ReceiveHeal(float Amount)
{
	FSADamageReceiver Receiver;
	Receiver.Health = Health;
	Receiver.HitFlash = HitFlash;
	Receiver.Text = Text.GetInterface();
	Receiver.NumberLocation = GetNumberLocation();
	return FSADamagePipeline::ReceiveHeal(Amount, Receiver);
}

void ASAUnit::AddStatModifier(const FSAStatModifier& Modifier)
{
	if (IsAlive())
	{
		Stats->AddModifier(Modifier);
		HitFlash->Flash(Modifier.AttackMultiplier >= 1.f ? FLinearColor(1.f, 0.8f, 0.2f) : FLinearColor(0.5f, 0.2f, 0.8f), 0.35f, 0.08f);
	}
}

void ASAUnit::HandleHealthChanged(float Current, float Max)
{
	HealthBar->SetPercent(Max > 0.f ? Current / Max : 0.f);
}

void ASAUnit::HandleDeath(AActor* DeadActor)
{
	SetCombatEnabled(false);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCharacterMovement()->DisableMovement();
	HealthBar->SetVisibility(false, true);
	NameTag->SetVisibility(false);
	DeathTime = 0.f;

	if (ISAFxService* FxService = Fx.GetInterface())
	{
		FSAFxRequest Request;
		Request.Preset = ESAFxPreset::Death;
		Request.Location = GetActorLocation();
		Request.Color = SAStyle::ElementColor(Definition.Element);
		Request.Scale = VisualScale;
		FxService->PlayFx(Request);
	}
}

void ASAUnit::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (NameTag->IsVisible())
	{
		SACameraFacing::FaceCamera(NameTag);
	}

	// 사망 연출: 0.5초간 축소 후 숨김 (전투 종료 시 BattleSession 이 일괄 파괴)
	if (DeathTime >= 0.f)
	{
		DeathTime += DeltaSeconds;
		const float Alpha = FMath::Clamp(DeathTime / 0.5f, 0.f, 1.f);
		VisualRoot->SetRelativeScale3D(FVector(VisualScale * (1.f - Alpha) + 0.01f));
		if (Alpha >= 1.f)
		{
			SetActorHiddenInGame(true);
			SetActorTickEnabled(false);
		}
	}
}

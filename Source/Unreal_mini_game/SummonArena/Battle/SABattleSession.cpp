#include "SummonArena/Battle/SABattleSession.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/Battle/SABattleRewards.h"
#include "SummonArena/Battle/SACombatantRegistry.h"
#include "SummonArena/Battle/SABattleCostPool.h"
#include "SummonArena/Battle/SAUnitFactory.h"
#include "SummonArena/Battle/SAWaveComposer.h"
#include "SummonArena/Battle/SAWaveDirector.h"
#include "SummonArena/Combat/SADamageFormula.h"
#include "SummonArena/Combat/SAHealthComponent.h"
#include "SummonArena/Combat/SAStatsComponent.h"
#include "SummonArena/Data/SAEnemyCatalog.h"
#include "SummonArena/Data/SAMonsterCatalog.h"
#include "SummonArena/Items/SADropTable.h"
#include "SummonArena/Items/SAItemPickup.h"
#include "SummonArena/Skills/SAStrategyRegistrySubsystem.h"
#include "SummonArena/Units/SACommander.h"
#include "SummonArena/Units/SAUnit.h"
#include "SummonArena/Core/SALog.h"
#include "SummonArena/Core/SASettings.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformTime.h"

namespace
{
	constexpr float GFirstWaveDelay = 1.5f;
	constexpr float GNextWaveDelay = 2.f;
}

ASABattleSession::ASABattleSession()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	// 기본 구현. 파생 세션에서 ObjectInitializer.SetDefaultSubobjectClass<...>(TEXT("DamageFormula")) 로 교체 가능
	DamageFormula = CreateDefaultSubobject<USAElementalDamageFormula>(TEXT("DamageFormula"));
	WaveComposer = CreateDefaultSubobject<USAScalingWaveComposer>(TEXT("WaveComposer"));
	RuleEvaluator = CreateDefaultSubobject<USABattleRuleEvaluator>(TEXT("RuleEvaluator"));
}

void ASABattleSession::SetDependencies(const FSABattleDependencies& InDependencies)
{
	Dependencies = InDependencies;
	const USASettings* Settings = GetDefault<USASettings>();

	WaveDirector = NewObject<USAWaveDirector>(this);
	Combatants = NewObject<USACombatantRegistry>(this);
	CostPool = NewObject<USABattleCostPool>(this);
	Rewards = NewObject<USABattleRewards>(this);
	Rewards->Configure(Settings->VictoryBaseReward, Settings->VictoryRewardPerStage, Settings->DefeatReward);
	DropTable = NewObject<USADropTable>(this);
	DropTable->Initialize(Dependencies.Items, Settings->ItemDropChance);
	UnitFactory = NewObject<USAUnitFactory>(this);
	UnitFactory->Initialize(Dependencies, DamageFormula.Get(), TScriptInterface<ISACombatantQuery>(Combatants.Get()));
	KillCostBonus = Settings->KillCostBonus;

	if (Dependencies.Strategies)
	{
		Executor = FSASkillExecutor(&Dependencies.Strategies->GetTargetingRules(), &Dependencies.Strategies->GetSkillEffects());
	}
}

bool ASABattleSession::StartBattle(const FSABattleSetup& Setup)
{
	Cleanup();
	if (!Dependencies.IsValid() || !Setup.PlayerController || !UnitFactory)
	{
		UE_LOG(LogSummonArena, Error, TEXT("StartBattle failed: dependencies are not set."));
		return false;
	}

	const USASettings* Settings = GetDefault<USASettings>();
	ISASpawnPointProvider* SpawnPoints = Dependencies.SpawnPoints.GetInterface();
	UWorld* World = GetWorld();

	Stage = FMath::Max(1, Setup.Stage);
	OwningController = Setup.PlayerController;
	Rng.Initialize(Stage * 7919 + static_cast<int32>(FPlatformTime::Cycles() & 0xFFFF));
	CostPool->Configure(Settings->MaxSkillCost, Settings->SkillCostPerSecond, Settings->StartingSkillCost);
	Rewards->Reset();
	bRunning = true;

	// 지휘관
	Commander = UnitFactory->SpawnCommander(World, SpawnPoints->GetCommanderSpawn(), TScriptInterface<ISABattleCommands>(this));
	if (Commander)
	{
		Combatants->Register(Commander);
		Commander->GetHealth()->OnDeath.AddUObject(this, &ASABattleSession::HandleCombatantDeath);
		Setup.PlayerController->Possess(Commander);
	}

	// 아군 편성 (최대 3)
	for (int32 Index = 0; Index < Setup.Team.Num() && Index < 3; ++Index)
	{
		const FSAMonsterDefinition* Definition = Dependencies.Monsters->FindMonster(Setup.Team[Index].Id);
		if (!Definition)
		{
			continue;
		}
		const FTransform SpawnTransform = SpawnPoints->GetAllySpawn(Index);
		if (ASAUnit* Unit = UnitFactory->SpawnUnit(World, *Definition, Setup.Team[Index].Level, ESATeam::Ally, false, SpawnTransform))
		{
			Allies.Add(Unit);
			Combatants->Register(Unit);
			Unit->GetHealth()->OnDeath.AddUObject(this, &ASABattleSession::HandleCombatantDeath);
			PlayFx(ESAFxPreset::SummonPillar, SpawnTransform.GetLocation() - FVector(0.f, 0.f, 100.f), SAStyle::RarityColor(Definition->Rarity), 0.6f);
		}
	}

	WaveDirector->Start(WaveComposer->GetWaveCount(Stage), GFirstWaveDelay);
	ShowBanner(SAText::Format(TEXT("banner.stage"), TEXT("STAGE {0}"), { Stage }), FLinearColor(1.f, 0.85f, 0.3f), 3.f);
	UE_LOG(LogSummonArena, Log, TEXT("Battle started: stage %d, %d allies, %d waves"), Stage, Allies.Num(), WaveDirector->GetTotalWaves());
	return true;
}

void ASABattleSession::SpawnNextWave()
{
	TArray<FSAEnemySpawn> Spawns;
	WaveComposer->BuildWave(Stage, WaveDirector->GetWavesSpawned(), *Dependencies.Enemies, Rng, Spawns);
	WaveDirector->MarkSpawned();

	ISASpawnPointProvider* SpawnPoints = Dependencies.SpawnPoints.GetInterface();
	for (int32 Index = 0; Index < Spawns.Num(); ++Index)
	{
		const FSAEnemySpawn& Spawn = Spawns[Index];
		const FTransform SpawnTransform = Spawn.bIsBoss ? SpawnPoints->GetBossSpawn() : SpawnPoints->GetEnemySpawn(Index, Rng);
		if (ASAUnit* Unit = UnitFactory->SpawnUnit(GetWorld(), Spawn.Definition, Spawn.Level, ESATeam::Enemy, Spawn.bIsBoss, SpawnTransform))
		{
			Enemies.Add(Unit);
			Combatants->Register(Unit);
			Unit->GetHealth()->OnDeath.AddUObject(this, &ASABattleSession::HandleCombatantDeath);
			const FLinearColor Color = Spawn.bIsBoss ? FLinearColor(0.9f, 0.05f, 0.05f) : FLinearColor(0.6f, 0.1f, 0.15f);
			PlayFx(Spawn.bIsBoss ? ESAFxPreset::SummonPillar : ESAFxPreset::Burst, SpawnTransform.GetLocation() - FVector(0.f, 0.f, 80.f), Color, Spawn.bIsBoss ? 1.2f : 1.5f);
		}
	}

	const bool bFinal = !WaveDirector->HasMoreWaves();
	ShowBanner(bFinal ? SAText::Get(TEXT("banner.final_wave"), TEXT("FINAL WAVE!")) : SAText::Format(TEXT("banner.wave"), TEXT("WAVE {0}"), { WaveDirector->GetWavesSpawned() }),
		bFinal ? FLinearColor(1.f, 0.3f, 0.2f) : FLinearColor(1.f, 0.85f, 0.3f), 3.f);
}

void ASABattleSession::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bRunning)
	{
		return;
	}
	CostPool->Tick(DeltaSeconds);
	if (WaveDirector->Tick(DeltaSeconds))
	{
		SpawnNextWave();
	}
}

void ASABattleSession::HandleCombatantDeath(AActor* DeadActor)
{
	if (!bRunning)
	{
		return;
	}
	const ISACombatant* Combatant = Cast<ISACombatant>(DeadActor);
	if (Combatant && Combatant->GetTeam() == ESATeam::Enemy)
	{
		CostPool->AddCost(KillCostBonus);
		TryDropItem(DeadActor->GetActorLocation());
	}
	EvaluateOutcome();
}

void ASABattleSession::EvaluateOutcome()
{
	FSABattleSnapshot Snapshot;
	Snapshot.bCommanderAlive = IsValid(Commander) && Commander->IsAlive();
	Snapshot.AlliesAlive = 0;
	for (const TObjectPtr<ASAUnit>& Unit : Allies)
	{
		Snapshot.AlliesAlive += (IsValid(Unit) && Unit->IsAlive()) ? 1 : 0;
	}
	Snapshot.EnemiesAlive = Combatants->CountLiving(ESATeam::Enemy);
	Snapshot.WavesSpawned = WaveDirector->GetWavesSpawned();
	Snapshot.TotalWaves = WaveDirector->GetTotalWaves();
	Snapshot.bWavePending = WaveDirector->IsWavePending();

	switch (RuleEvaluator->Evaluate(Snapshot))
	{
	case ESABattleOutcome::Victory:
		FinishBattle(true);
		break;
	case ESABattleOutcome::Defeat:
		FinishBattle(false);
		break;
	case ESABattleOutcome::Ongoing:
	default:
		if (Snapshot.EnemiesAlive == 0 && Snapshot.WavesSpawned > 0)
		{
			WaveDirector->NotifyWaveCleared(GNextWaveDelay);
		}
		break;
	}
}

void ASABattleSession::TryDropItem(const FVector& Location)
{
	const FSAItemDefinition* Item = DropTable->Roll(Rng);
	if (!Item)
	{
		return;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector DropLocation(Location.X, Location.Y, 70.f);
	if (ASAItemPickup* Pickup = GetWorld()->SpawnActor<ASAItemPickup>(ASAItemPickup::StaticClass(), DropLocation, FRotator::ZeroRotator, Params))
	{
		Pickup->InitPickup(*Item, FSAOnItemCollected::CreateUObject(this, &ASABattleSession::HandleItemCollected));
		Pickups.Add(Pickup);
		PlayFx(ESAFxPreset::Burst, DropLocation, Item->Color, 0.8f);
	}
}

void ASABattleSession::HandleItemCollected(const FSAItemDefinition& Item, AActor* Collector)
{
	if (!bRunning || !Collector)
	{
		return;
	}
	// 아이템도 스킬과 같은 실행기 사용 (시전자 = 주운 지휘관)
	const USAStatsComponent* Stats = Collector->FindComponentByClass<USAStatsComponent>();
	const FSASkillContext Context = MakeContext(Collector, ESATeam::Ally, Stats ? Stats->GetAttack() : 0.f, 0.f, Stats ? Stats->GetElement() : ESAElement::Light);
	Executor.Execute(Item.Targeting, Item.Effects, Item.FxPreset, Item.Color, Context);
	ShowBanner(Item.Label, Item.Color, 1.4f);
}

bool ASABattleSession::TryActivateTeamSkill(int32 SlotIndex)
{
	if (!bRunning || !Allies.IsValidIndex(SlotIndex))
	{
		return false;
	}
	ASAUnit* Unit = Allies[SlotIndex];
	if (!IsValid(Unit) || !Unit->IsAlive() || !Unit->HasSkill())
	{
		return false;
	}
	const FSASkillDefinition& Skill = Unit->GetSkillDefinition();
	if (CostPool->GetCurrentCost() + KINDA_SMALL_NUMBER < Skill.Cost)
	{
		return false;
	}

	const USAStatsComponent* Stats = Unit->GetStats();
	const FSAMonsterDefinition& Def = Unit->GetDefinition();
	const FSASkillContext Context = MakeContext(Unit, ESATeam::Ally, Stats->GetAttack(), FMath::Max(0.2f, Stats->GetCritChance()), Def.Element);

	// 대상이 없으면 실행 실패 -> 코스트 미소모
	if (!Executor.Execute(Skill.Targeting, Skill.Effects, Skill.FxPreset, SAStyle::ElementColor(Def.Element), Context))
	{
		return false;
	}
	CostPool->TrySpendCost(Skill.Cost);

	if (ISAFloatingTextService* Text = Dependencies.Text.GetInterface())
	{
		FSAFloatingTextRequest Request;
		Request.Text = Skill.Name;
		Request.Location = Unit->GetActorLocation() + FVector(0.f, 0.f, 220.f);
		Request.Color = SAStyle::RarityColor(Def.Rarity);
		Request.Scale = 1.6f;
		Request.Lifetime = 1.4f;
		Text->ShowText(Request);
	}
	PlayFx(ESAFxPreset::Shockwave, Unit->GetActorLocation(), SAStyle::ElementColor(Def.Element), 2.2f);
	return true;
}

FSASkillContext ASABattleSession::MakeContext(AActor* Caster, ESATeam Team, float Attack, float CritChance, ESAElement Element)
{
	FSASkillContext Context;
	Context.Caster = Caster;
	Context.CasterTeam = Team;
	Context.CasterAttack = Attack;
	Context.CritChance = CritChance;
	Context.Element = Element;
	Context.Combatants = Combatants.Get();
	Context.CostPool = CostPool.Get();
	Context.Rewards = Rewards.Get();
	Context.Fx = Dependencies.Fx;
	Context.Rng = &Rng;
	return Context;
}

void ASABattleSession::FinishBattle(bool bVictory)
{
	if (!bRunning)
	{
		return;
	}
	bRunning = false;
	WaveDirector->Stop();

	for (const TObjectPtr<ASAUnit>& Unit : Allies)
	{
		if (IsValid(Unit)) { Unit->SetCombatEnabled(false); }
	}
	for (const TObjectPtr<ASAUnit>& Unit : Enemies)
	{
		if (IsValid(Unit)) { Unit->SetCombatEnabled(false); }
	}
	if (IsValid(Commander))
	{
		Commander->SetCombatEnabled(false);
		const FLinearColor Color = bVictory ? FLinearColor(1.f, 0.8f, 0.2f) : FLinearColor(0.5f, 0.1f, 0.1f);
		PlayFx(ESAFxPreset::SummonPillar, Commander->GetActorLocation() - FVector(0.f, 0.f, 90.f), Color, 1.2f);
	}
	ShowBanner(bVictory ? SAText::Get(TEXT("banner.victory"), TEXT("VICTORY!")) : SAText::Get(TEXT("banner.defeat"), TEXT("DEFEAT...")), bVictory ? FLinearColor(1.f, 0.8f, 0.2f) : FLinearColor(1.f, 0.3f, 0.3f), 4.f);

	const int32 Reward = Rewards->CalculateReward(bVictory, Stage);
	UE_LOG(LogSummonArena, Log, TEXT("Battle finished: %s, reward %d"), bVictory ? TEXT("VICTORY") : TEXT("DEFEAT"), Reward);
	OnBattleFinished.Broadcast(bVictory, Reward);
}

void ASABattleSession::Cleanup()
{
	bRunning = false;
	if (WaveDirector)
	{
		WaveDirector->Stop();
	}
	if (APlayerController* PC = OwningController.Get())
	{
		if (IsValid(Commander) && PC->GetPawn() == Commander)
		{
			PC->UnPossess();
		}
	}
	for (const TObjectPtr<ASAUnit>& Unit : Allies)
	{
		if (IsValid(Unit)) { Unit->Destroy(); }
	}
	for (const TObjectPtr<ASAUnit>& Unit : Enemies)
	{
		if (IsValid(Unit)) { Unit->Destroy(); }
	}
	for (const TWeakObjectPtr<ASAItemPickup>& Pickup : Pickups)
	{
		if (Pickup.IsValid()) { Pickup->Destroy(); }
	}
	if (IsValid(Commander))
	{
		Commander->Destroy();
	}
	Allies.Reset();
	Enemies.Reset();
	Pickups.Reset();
	Commander = nullptr;
	if (Combatants)
	{
		Combatants->Clear();
	}
}

void ASABattleSession::PlayFx(ESAFxPreset Preset, const FVector& Location, const FLinearColor& Color, float Scale) const
{
	if (ISAFxService* Fx = Dependencies.Fx.GetInterface())
	{
		FSAFxRequest Request;
		Request.Preset = Preset;
		Request.Location = Location;
		Request.Color = Color;
		Request.Scale = Scale;
		Fx->PlayFx(Request);
	}
}

void ASABattleSession::ShowBanner(const FString& Message, const FLinearColor& Color, float Scale) const
{
	ISAFloatingTextService* Text = Dependencies.Text.GetInterface();
	if (!Text)
	{
		return;
	}
	FSAFloatingTextRequest Request;
	Request.Text = Message;
	Request.Location = (IsValid(Commander) ? Commander->GetActorLocation() : FVector::ZeroVector) + FVector(450.f, 0.f, 320.f);
	Request.Color = Color;
	Request.Scale = Scale;
	Request.Lifetime = 1.8f;
	Text->ShowText(Request);
}

// ---------------------------------------------------------------- ISABattleStatus

int32 ASABattleSession::GetCurrentWave() const
{
	return WaveDirector ? WaveDirector->GetWavesSpawned() : 0;
}

int32 ASABattleSession::GetTotalWaves() const
{
	return WaveDirector ? WaveDirector->GetTotalWaves() : 0;
}

int32 ASABattleSession::GetEnemiesRemaining() const
{
	return Combatants ? Combatants->CountLiving(ESATeam::Enemy) : 0;
}

float ASABattleSession::GetCurrentCost() const
{
	return CostPool ? CostPool->GetCurrentCost() : 0.f;
}

float ASABattleSession::GetMaxCost() const
{
	return CostPool ? CostPool->GetMaxCost() : 1.f;
}

float ASABattleSession::GetCommanderHealthPercent() const
{
	return IsValid(Commander) ? Commander->GetHealthPercent() : 0.f;
}

int32 ASABattleSession::GetBonusGems() const
{
	return Rewards ? Rewards->GetBonusGems() : 0;
}

void ASABattleSession::GetTeamSlots(TArray<FSATeamSlotView>& OutSlots) const
{
	OutSlots.Reset();
	const float Cost = GetCurrentCost();
	for (const TObjectPtr<ASAUnit>& Unit : Allies)
	{
		FSATeamSlotView View;
		if (IsValid(Unit))
		{
			const FSAMonsterDefinition& Def = Unit->GetDefinition();
			View.Name = Def.Name;
			View.Level = Unit->GetLevel();
			View.Element = Def.Element;
			View.Rarity = Def.Rarity;
			View.HealthPercent = Unit->GetHealthPercent();
			View.bAlive = Unit->IsAlive();
			if (Unit->HasSkill())
			{
				View.SkillName = Unit->GetSkillDefinition().Name;
				View.SkillCost = Unit->GetSkillDefinition().Cost;
			}
			View.bSkillAffordable = bRunning && View.bAlive && Unit->HasSkill() && Cost + KINDA_SMALL_NUMBER >= View.SkillCost;
		}
		OutSlots.Add(View);
	}
}

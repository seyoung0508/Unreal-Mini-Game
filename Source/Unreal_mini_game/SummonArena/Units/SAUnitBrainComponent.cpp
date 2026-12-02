#include "SummonArena/Units/SAUnitBrainComponent.h"
#include "SummonArena/Combat/SABasicAttackStrategies.h"
#include "SummonArena/Combat/SAStatsComponent.h"
#include "GameFramework/Pawn.h"

USAUnitBrainComponent::USAUnitBrainComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void USAUnitBrainComponent::Setup(const FSetup& InSetup)
{
	Combatants = InSetup.Combatants;
	Fx = InSetup.Fx;
	TargetSelector = InSetup.TargetSelector;
	AttackBehavior = InSetup.AttackBehavior;
	Team = InSetup.Team;
	Stats = GetOwner() ? GetOwner()->FindComponentByClass<USAStatsComponent>() : nullptr;
	AttackCooldown = FMath::FRandRange(0.2f, 0.8f); // 동시에 때리지 않도록 흩뿌림
	RetargetTimer = 0.f;
	State = ESABrainState::Idle;
}

void USAUnitBrainComponent::SetBrainEnabled(bool bEnabled)
{
	const bool bCanRun = bEnabled && Combatants.GetInterface() && TargetSelector && AttackBehavior;
	SetComponentTickEnabled(bCanRun);
	if (!bCanRun)
	{
		State = ESABrainState::Idle;
		CurrentTarget.Reset();
	}
}

bool USAUnitBrainComponent::IsTargetValid(const AActor* Target) const
{
	const ISACombatant* Combatant = Cast<ISACombatant>(Target);
	return IsValid(Target) && Combatant && Combatant->IsAlive();
}

void USAUnitBrainComponent::Retarget()
{
	RetargetTimer = 0.6f;
	ISACombatantQuery* Query = Combatants.GetInterface();
	if (!Query || !TargetSelector)
	{
		CurrentTarget.Reset();
		return;
	}
	TArray<AActor*> Candidates;
	Query->GetLivingCombatants(SATeamUtil::Opposite(Team), Candidates);
	CurrentTarget = TargetSelector->SelectTarget(GetOwner(), Candidates);
}

void USAUnitBrainComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn || !Stats || !AttackBehavior)
	{
		return;
	}

	AttackCooldown -= DeltaTime;
	RetargetTimer -= DeltaTime;
	if (!IsTargetValid(CurrentTarget.Get()) || RetargetTimer <= 0.f)
	{
		Retarget();
	}

	AActor* Target = CurrentTarget.Get();
	if (!IsTargetValid(Target))
	{
		State = ESABrainState::Idle;
		return;
	}

	FVector ToTarget = Target->GetActorLocation() - Pawn->GetActorLocation();
	ToTarget.Z = 0.f;
	const float Distance = ToTarget.Size();
	const float Range = Stats->GetBaseStats().AttackRange + 40.f; // 캡슐 반경 보정

	if (Distance > Range)
	{
		State = ESABrainState::Chasing;
		Pawn->AddMovementInput(ToTarget.GetSafeNormal(), 1.f);
		return;
	}

	State = ESABrainState::Attacking;
	Pawn->SetActorRotation(FRotator(0.f, ToTarget.Rotation().Yaw, 0.f));
	if (AttackCooldown <= 0.f)
	{
		AttackCooldown = FMath::Max(0.1f, Stats->GetBaseStats().AttackInterval);

		FSAAttackContext Context;
		Context.Attacker = Pawn;
		Context.Target = Target;
		Context.Damage.Instigator = Pawn;
		Context.Damage.BaseDamage = Stats->GetAttack();
		Context.Damage.Element = Stats->GetElement();
		Context.Damage.CritChance = Stats->GetCritChance();
		Context.AttackerTeam = Team;
		Context.Fx = Fx;
		AttackBehavior->Execute(Context);
	}
}

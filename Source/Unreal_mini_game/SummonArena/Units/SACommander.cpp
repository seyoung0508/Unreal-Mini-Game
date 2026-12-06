#include "SummonArena/Units/SACommander.h"
#include "SummonArena/Core/SAText.h"
#include "SummonArena/Units/SAAppearanceBuilder.h"
#include "SummonArena/Units/SAHitFlashComponent.h"
#include "SummonArena/Units/SAWorldHealthBarComponent.h"
#include "SummonArena/Combat/SADamageFormula.h"
#include "SummonArena/Combat/SADamagePipeline.h"
#include "SummonArena/Combat/SAHealthComponent.h"
#include "SummonArena/Combat/SAProjectile.h"
#include "SummonArena/Combat/SAStatsComponent.h"
#include "SummonArena/Input/SARuntimeInputFactory.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimInstance.h"
#include "SummonArena/Core/SAText.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

ASACommander::ASACommander()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessPlayer = EAutoReceiveInput::Disabled; // BattleSession 이 직접 Possess
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	GetCapsuleComponent()->InitCapsuleSize(40.f, 95.f);
	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = true;
	Move->RotationRate = FRotator(0.f, 720.f, 0.f);
	Move->MaxWalkSpeed = 600.f;

	// 블루 아카이브 느낌의 비스듬한 탑다운 카메라 (회전 고정, +X 방향 = 적 진영)
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->SetUsingAbsoluteRotation(true);
	SpringArm->SetRelativeRotation(FRotator(-52.f, 0.f, 0.f));
	SpringArm->TargetArmLength = 1900.f;
	SpringArm->TargetOffset = FVector(500.f, 0.f, 0.f);
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 5.f;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->SetFieldOfView(55.f);

	Health = CreateDefaultSubobject<USAHealthComponent>(TEXT("Health"));
	Stats = CreateDefaultSubobject<USAStatsComponent>(TEXT("Stats"));
	HitFlash = CreateDefaultSubobject<USAHitFlashComponent>(TEXT("HitFlash"));

	VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
	VisualRoot->SetupAttachment(GetCapsuleComponent());
	VisualRoot->SetRelativeLocation(FVector(0.f, 0.f, -95.f));

	HealthBar = CreateDefaultSubobject<USAWorldHealthBarComponent>(TEXT("HealthBar"));
	HealthBar->SetupAttachment(GetCapsuleComponent());
	HealthBar->SetRelativeLocation(FVector(0.f, 0.f, 130.f));
}

void ASACommander::InitializeCommander(const FSACommanderSetup& Setup)
{
	Formula = Setup.Formula;
	Combatants = Setup.Combatants;
	Commands = Setup.Commands;
	Fx = Setup.Fx;
	Text = Setup.Text;

	Stats->SetBaseStats(Setup.Stats, Setup.Element);
	Health->InitHealth(Setup.Stats.MaxHealth);
	GetCharacterMovement()->MaxWalkSpeed = Setup.Stats.MoveSpeed;
	Health->OnDeath.AddUObject(this, &ASACommander::HandleDeath);
	Health->OnHealthChanged.AddUObject(this, &ASACommander::HandleHealthChanged);

	if (!ApplySkeletalAppearance(Setup.SkeletalMesh, Setup.AnimClass))
	{
		// 마네킹이 없으면 데이터 기반 도형 외형
		FSAAppearanceContext Context;
		Context.Element = Setup.Element;
		Context.Team = ESATeam::Ally;
		const FSABuiltAppearance Built = FSAAppearanceBuilder::Build(this, VisualRoot, Setup.Appearance, Context);
		CapsuleHalfHeight = Built.CapsuleHalfHeight;
		GetCapsuleComponent()->SetCapsuleSize(Built.CapsuleRadius, Built.CapsuleHalfHeight);
		VisualRoot->SetRelativeLocation(FVector(0.f, 0.f, -Built.CapsuleHalfHeight));
		HitFlash->RegisterParts(Built.Parts, Built.BaseColors, VisualRoot, 1.f);
	}
	HealthBar->SetRelativeLocation(FVector(0.f, 0.f, CapsuleHalfHeight + 30.f));
	HealthBar->SetFillColor(FLinearColor(0.3f, 0.85f, 1.f));

	SetCombatEnabled(true);
}

bool ASACommander::ApplySkeletalAppearance(USkeletalMesh* SkeletalMesh, UClass* AnimClass)
{
	USkeletalMeshComponent* MeshComponent = GetMesh();
	if (!SkeletalMesh || !MeshComponent)
	{
		return false;
	}
	// 템플릿 마네킹 기준: 캡슐 42 x 96, 메시는 발바닥이 캡슐 바닥, +Y 를 바라보므로 -90도 회전
	CapsuleHalfHeight = 96.f;
	GetCapsuleComponent()->SetCapsuleSize(42.f, CapsuleHalfHeight);
	MeshComponent->SetSkeletalMeshAsset(SkeletalMesh);
	if (AnimClass)
	{
		MeshComponent->SetAnimInstanceClass(AnimClass);
	}
	MeshComponent->SetRelativeLocation(FVector(0.f, 0.f, -CapsuleHalfHeight));
	MeshComponent->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	MeshComponent->SetVisibility(true);
	VisualRoot->SetVisibility(false, true);
	return true;
}

void ASACommander::SetCombatEnabled(bool bEnabled)
{
	bCombatEnabled = bEnabled;
	if (!bEnabled)
	{
		GetCharacterMovement()->StopMovementImmediately();
	}
}

void ASACommander::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (!MappingContext)
	{
		const FSACommanderInput Input = FSARuntimeInputFactory::CreateCommanderInput(this);
		MappingContext = Input.Context;
		MoveAction = Input.Move;
		FireAction = Input.Fire;
		SkillActions.Reset();
		for (UInputAction* Action : Input.Skills)
		{
			SkillActions.Add(Action);
		}
	}

	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!Input || SkillActions.Num() < 3)
	{
		return;
	}
	Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASACommander::HandleMove);
	Input->BindAction(FireAction, ETriggerEvent::Triggered, this, &ASACommander::HandleFire);
	Input->BindAction(SkillActions[0], ETriggerEvent::Started, this, &ASACommander::HandleSkill1);
	Input->BindAction(SkillActions[1], ETriggerEvent::Started, this, &ASACommander::HandleSkill2);
	Input->BindAction(SkillActions[2], ETriggerEvent::Started, this, &ASACommander::HandleSkill3);
}

void ASACommander::UnPossessed()
{
	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->RemoveMappingContext(MappingContext);
		}
	}
	Super::UnPossessed();
}

void ASACommander::HandleMove(const FInputActionValue& Value)
{
	if (!bCombatEnabled || !IsAlive())
	{
		return;
	}
	// 카메라가 +X 를 보도록 고정되어 있으므로 월드 축 기준 이동
	const FVector2D Axis = Value.Get<FVector2D>();
	AddMovementInput(FVector::ForwardVector, Axis.Y);
	AddMovementInput(FVector::RightVector, Axis.X);
}

AActor* ASACommander::FindAimTarget() const
{
	const ISACombatantQuery* Query = Combatants.GetInterface();
	if (!Query)
	{
		return nullptr;
	}
	TArray<AActor*> Enemies;
	Query->GetLivingCombatants(ESATeam::Enemy, Enemies);

	AActor* Best = nullptr;
	float BestDistSq = FMath::Square(Stats->GetBaseStats().AttackRange);
	for (AActor* Enemy : Enemies)
	{
		const float DistSq = FVector::DistSquared2D(GetActorLocation(), Enemy->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Enemy;
		}
	}
	return Best;
}

void ASACommander::HandleFire()
{
	if (!bCombatEnabled || !IsAlive() || FireCooldown > 0.f)
	{
		return;
	}
	FireCooldown = FMath::Max(0.05f, Stats->GetBaseStats().AttackInterval);

	AActor* Target = FindAimTarget();
	ASAProjectile::FLaunchParams Params;
	Params.From = GetActorLocation() + GetActorForwardVector() * 50.f + FVector(0.f, 0.f, 50.f);
	Params.Direction = Target ? (Target->GetActorLocation() - Params.From).GetSafeNormal() : GetActorForwardVector();
	Params.HomingTarget = Target;
	Params.Damage.Instigator = this;
	Params.Damage.BaseDamage = Stats->GetAttack();
	Params.Damage.Element = Stats->GetElement();
	Params.Damage.CritChance = Stats->GetCritChance();
	Params.OwnerTeam = ESATeam::Ally;
	Params.Speed = 2200.f;
	Params.Size = 0.8f;
	Params.Fx = Fx;
	if (Target)
	{
		SetActorRotation(FRotator(0.f, Params.Direction.Rotation().Yaw, 0.f));
	}
	ASAProjectile::Launch(GetWorld(), Params);
}

void ASACommander::RequestSkill(int32 SlotIndex)
{
	if (!bCombatEnabled || !IsAlive())
	{
		return;
	}
	ISABattleCommands* BattleCommands = Commands.GetInterface();
	if (BattleCommands && !BattleCommands->TryActivateTeamSkill(SlotIndex))
	{
		ShowText(SAText::Get(TEXT("commander.not_ready"), TEXT("아직 사용할 수 없음")), FLinearColor(0.7f, 0.7f, 0.75f));
	}
}

void ASACommander::ShowText(const FString& Message, const FLinearColor& Color) const
{
	if (ISAFloatingTextService* TextService = Text.GetInterface())
	{
		FSAFloatingTextRequest Request;
		Request.Text = Message;
		Request.Location = GetActorLocation() + FVector(0.f, 0.f, CapsuleHalfHeight + 80.f);
		Request.Color = Color;
		Request.Lifetime = 0.7f;
		TextService->ShowText(Request);
	}
}

bool ASACommander::IsAlive() const
{
	return Health && Health->IsAlive();
}

float ASACommander::GetHealthPercent() const
{
	return Health ? Health->GetPercent() : 0.f;
}

float ASACommander::GetMaxHealth() const
{
	return Health ? Health->GetMax() : 0.f;
}

FSADamageResult ASACommander::ReceiveDamage(const FSADamageRequest& Request)
{
	FSADamageReceiver Receiver;
	Receiver.Health = Health;
	Receiver.Stats = Stats;
	Receiver.Formula = Formula;
	Receiver.HitFlash = HitFlash;
	Receiver.Text = Text.GetInterface();
	Receiver.NumberLocation = GetActorLocation() + FVector(0.f, 0.f, CapsuleHalfHeight + 40.f);
	return FSADamagePipeline::ReceiveDamage(Request, Receiver);
}

float ASACommander::ReceiveHeal(float Amount)
{
	FSADamageReceiver Receiver;
	Receiver.Health = Health;
	Receiver.HitFlash = HitFlash;
	Receiver.Text = Text.GetInterface();
	Receiver.NumberLocation = GetActorLocation() + FVector(0.f, 0.f, CapsuleHalfHeight + 40.f);
	return FSADamagePipeline::ReceiveHeal(Amount, Receiver);
}

void ASACommander::AddStatModifier(const FSAStatModifier& Modifier)
{
	if (IsAlive())
	{
		Stats->AddModifier(Modifier);
		HitFlash->Flash(FLinearColor(1.f, 0.8f, 0.2f), 0.35f, 0.05f);
	}
}

void ASACommander::HandleHealthChanged(float Current, float Max)
{
	HealthBar->SetPercent(Max > 0.f ? Current / Max : 0.f);
}

void ASACommander::HandleDeath(AActor* DeadActor)
{
	SetCombatEnabled(false);
	VisualRoot->SetVisibility(false, true);
	GetMesh()->SetVisibility(false);
	HealthBar->SetVisibility(false, true);
	if (ISAFxService* FxService = Fx.GetInterface())
	{
		FSAFxRequest Request;
		Request.Preset = ESAFxPreset::Death;
		Request.Location = GetActorLocation();
		Request.Color = FLinearColor(0.4f, 0.9f, 1.f);
		Request.Scale = 1.5f;
		FxService->PlayFx(Request);
	}
}

void ASACommander::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	FireCooldown = FMath::Max(0.f, FireCooldown - DeltaSeconds);
}

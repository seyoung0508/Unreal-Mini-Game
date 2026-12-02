#include "SummonArena/Combat/SAProjectile.h"
#include "SummonArena/Core/SAAssets.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/ProjectileMovementComponent.h"

ASAProjectile::ASAProjectile()
{
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(22.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Collision->SetGenerateOverlapEvents(true);
	RootComponent = Collision;

	Mesh = SAAssets::CreateVisualPart(this, Collision, TEXT("Mesh"));
	Mesh->SetRelativeScale3D(FVector(0.3f));
	Mesh->SetCastShadow(false);

	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Collision);
	Glow->SetIntensityUnits(ELightUnits::Candelas);
	Glow->SetIntensity(20.f);
	Glow->SetAttenuationRadius(250.f);
	Glow->SetCastShadows(false);

	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	Movement->InitialSpeed = 0.f;
	Movement->MaxSpeed = 3000.f;
	Movement->ProjectileGravityScale = 0.f;
	Movement->bRotationFollowsVelocity = true;

	InitialLifeSpan = 3.f;
}

ASAProjectile* ASAProjectile::Launch(UWorld* World, const FLaunchParams& Params)
{
	if (!World)
	{
		return nullptr;
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ASAProjectile* Projectile = World->SpawnActor<ASAProjectile>(ASAProjectile::StaticClass(), Params.From, Params.Direction.Rotation(), SpawnParams);
	if (Projectile)
	{
		Projectile->Configure(Params);
	}
	return Projectile;
}

void ASAProjectile::Configure(const FLaunchParams& Params)
{
	DamageRequest = Params.Damage;
	OwnerTeam = Params.OwnerTeam;
	Fx = Params.Fx;

	const FLinearColor Color = SAStyle::ElementColor(DamageRequest.Element);
	SAAssets::ApplyShape(Mesh, ESAShape::Sphere, Color);
	Mesh->SetRelativeScale3D(FVector(0.3f * Params.Size));
	Glow->SetLightColor(Color);

	Movement->MaxSpeed = Params.Speed;
	Movement->Velocity = Params.Direction.GetSafeNormal() * Params.Speed;
	if (Params.HomingTarget && Params.HomingTarget->GetRootComponent())
	{
		Movement->bIsHomingProjectile = true;
		Movement->HomingAccelerationMagnitude = 8000.f;
		Movement->HomingTargetComponent = Params.HomingTarget->GetRootComponent();
	}

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ASAProjectile::HandleOverlap);
}

void ASAProjectile::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bConsumed || !OtherActor || OtherActor == this)
	{
		return;
	}
	const ISACombatant* Combatant = Cast<ISACombatant>(OtherActor);
	ISADamageable* Damageable = Cast<ISADamageable>(OtherActor);
	if (!Combatant || !Damageable || !Combatant->IsAlive() || Combatant->GetTeam() == OwnerTeam)
	{
		return;
	}

	bConsumed = true;
	Damageable->ReceiveDamage(DamageRequest);
	if (ISAFxService* FxService = Fx.GetInterface())
	{
		FSAFxRequest Request;
		Request.Preset = ESAFxPreset::HitSpark;
		Request.Location = GetActorLocation();
		Request.Color = SAStyle::ElementColor(DamageRequest.Element);
		FxService->PlayFx(Request);
	}
	Destroy();
}

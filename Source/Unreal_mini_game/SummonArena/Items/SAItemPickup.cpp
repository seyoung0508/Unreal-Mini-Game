#include "SummonArena/Items/SAItemPickup.h"
#include "SummonArena/Core/SAAssets.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/FX/SACameraFacing.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"

ASAItemPickup::ASAItemPickup()
{
	PrimaryActorTick.bCanEverTick = true;

	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	Trigger->InitSphereRadius(90.f);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
	RootComponent = Trigger;

	Mesh = SAAssets::CreateVisualPart(this, Trigger, TEXT("Mesh"));
	Mesh->SetRelativeScale3D(FVector(0.35f));

	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Trigger);
	Glow->SetIntensityUnits(ELightUnits::Candelas);
	Glow->SetIntensity(30.f);
	Glow->SetAttenuationRadius(300.f);
	Glow->SetCastShadows(false);

	Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
	Label->SetupAttachment(Trigger);
	Label->SetRelativeLocation(FVector(0.f, 0.f, 70.f));
	Label->SetHorizontalAlignment(EHTA_Center);
	Label->SetWorldSize(22.f);
	Label->SetCastShadow(false);

	InitialLifeSpan = 15.f;
}

void ASAItemPickup::InitPickup(const FSAItemDefinition& InItem, FSAOnItemCollected InOnCollected)
{
	Item = InItem;
	OnCollected = MoveTemp(InOnCollected);

	SAAssets::ApplyShape(Mesh, ESAShape::Cube, Item.Color);
	Glow->SetLightColor(Item.Color);
	Label->SetText(FText::FromString(Item.Label));
	Label->SetTextRenderColor(Item.Color.ToFColor(true));

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASAItemPickup::HandleOverlap);
}

void ASAItemPickup::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age += DeltaSeconds;

	Mesh->SetRelativeRotation(FRotator(45.f, Age * 120.f, 45.f));
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, 10.f * FMath::Sin(Age * 3.f)));
	SACameraFacing::FaceCamera(Label);

	// 사라지기 3초 전부터 깜빡임
	const float LifeLeft = GetLifeSpan();
	if (LifeLeft > 0.f && LifeLeft < 3.f)
	{
		Mesh->SetVisibility(FMath::Fmod(Age, 0.3f) < 0.15f);
	}
}

void ASAItemPickup::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	const ISAItemCollector* Collector = Cast<ISAItemCollector>(OtherActor);
	if (bCollected || !Collector || !Collector->CanCollectItems())
	{
		return;
	}
	bCollected = true;
	OnCollected.ExecuteIfBound(Item, OtherActor);
	Destroy();
}

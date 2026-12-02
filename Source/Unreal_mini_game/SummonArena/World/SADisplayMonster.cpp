#include "SummonArena/World/SADisplayMonster.h"
#include "SummonArena/FX/SACameraFacing.h"
#include "SummonArena/Units/SAAppearanceBuilder.h"
#include "Components/TextRenderComponent.h"

ASADisplayMonster::ASADisplayMonster()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
	VisualRoot->SetupAttachment(Root);

	NameTag = CreateDefaultSubobject<UTextRenderComponent>(TEXT("NameTag"));
	NameTag->SetupAttachment(Root);
	NameTag->SetHorizontalAlignment(EHTA_Center);
	NameTag->SetVerticalAlignment(EVRTA_TextCenter);
	NameTag->SetWorldSize(24.f);
	NameTag->SetCastShadow(false);
}

void ASADisplayMonster::InitDisplay(const FSAMonsterDefinition& Definition, int32 Level, const FSAAppearanceDefinition* Appearance)
{
	FSAAppearanceContext Context;
	Context.Element = Definition.Element;
	Context.Rarity = Definition.Rarity;
	Context.Team = ESATeam::Ally;
	Context.BodyScale = Definition.BodyScale;
	const FSABuiltAppearance Built = FSAAppearanceBuilder::Build(this, VisualRoot, Appearance, Context);

	SpawnScale = FMath::Max(0.3f, Definition.BodyScale);
	VisualRoot->SetRelativeScale3D(FVector(0.01f)); // 등장 시 커지는 연출
	NameTag->SetRelativeLocation(FVector(0.f, 0.f, Built.CapsuleHalfHeight * 2.f + 45.f));
	NameTag->SetText(FText::FromString(FString::Printf(TEXT("%s  %s  Lv.%d"), *SAStyle::RarityLabel(Definition.Rarity), *Definition.Name, Level)));
	NameTag->SetTextRenderColor(SAStyle::RarityColor(Definition.Rarity).ToFColor(true));
	Age = 0.f;
}

void ASADisplayMonster::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age += DeltaSeconds;

	// 등장 팝 (0.35초) + 숨쉬듯 위아래 + 천천히 회전
	const float Pop = FMath::Clamp(Age / 0.35f, 0.f, 1.f);
	const float Overshoot = 1.f + 0.15f * FMath::Sin(Pop * UE_PI);
	const float Breath = 1.f + 0.03f * FMath::Sin(Age * 2.5f);
	VisualRoot->SetRelativeScale3D(FVector(SpawnScale * Pop * Overshoot * Breath));
	VisualRoot->SetRelativeLocation(FVector(0.f, 0.f, 6.f * FMath::Sin(Age * 2.f)));
	VisualRoot->SetRelativeRotation(FRotator(0.f, 15.f * FMath::Sin(Age * 0.8f), 0.f));
	SACameraFacing::FaceCamera(NameTag);
}

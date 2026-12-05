#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UObject/ScriptInterface.h"
#include "SummonArena/Core/SAInterfaces.h"
#include "SummonArena/Core/SATypes.h"
#include "SACommander.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USAHealthComponent;
class USAStatsComponent;
class USAHitFlashComponent;
class USAWorldHealthBarComponent;
class USADamageFormula;
class USkeletalMesh;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/** 지휘관 생성 시 주입되는 것 */
struct FSACommanderSetup
{
	FSAStatBlock Stats;
	ESAElement Element = ESAElement::Light;
	const FSAAppearanceDefinition* Appearance = nullptr;
	/** 있으면 도형 대신 스켈레탈 메시 + 애니메이션 사용 */
	USkeletalMesh* SkeletalMesh = nullptr;
	UClass* AnimClass = nullptr;
	USADamageFormula* Formula = nullptr;
	TScriptInterface<ISACombatantQuery> Combatants;
	TScriptInterface<ISABattleCommands> Commands;
	TScriptInterface<ISAFxService> Fx;
	TScriptInterface<ISAFloatingTextService> Text;
};

/**
 * 플레이어 캐릭터 "지휘관".
 *  - WASD 이동 (Enhanced Input, 런타임 생성)
 *  - Space / 좌클릭: 사거리 내 가장 가까운 적 자동 조준 사격
 *  - 1/2/3: ISABattleCommands 로 편성 슬롯 EX 스킬 발동 "요청"만 보냄 (스킬 규칙은 모름)
 *  - 아이템을 주울 수 있는 유일한 대상 (ISAItemCollector). 쓰러지면 패배.
 */
UCLASS()
class UNREAL_MINI_GAME_API ASACommander : public ACharacter,
	public ISACombatant, public ISADamageable, public ISAHealable, public ISAModifiable, public ISAItemCollector
{
	GENERATED_BODY()

public:
	ASACommander();

	void InitializeCommander(const FSACommanderSetup& Setup);
	void SetCombatEnabled(bool bEnabled);
	USAHealthComponent* GetHealth() const { return Health; }

	// ISACombatant
	virtual ESATeam GetTeam() const override { return ESATeam::Ally; }
	virtual bool IsAlive() const override;
	virtual float GetHealthPercent() const override;
	// ISADamageable
	virtual FSADamageResult ReceiveDamage(const FSADamageRequest& Request) override;
	// ISAHealable
	virtual float ReceiveHeal(float Amount) override;
	virtual float GetMaxHealth() const override;
	// ISAModifiable
	virtual void AddStatModifier(const FSAStatModifier& Modifier) override;
	// ISAItemCollector
	virtual bool CanCollectItems() const override { return bCombatEnabled && IsAlive(); }

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void UnPossessed() override;

private:
	void HandleMove(const FInputActionValue& Value);
	void HandleFire();
	void HandleSkill1() { RequestSkill(0); }
	void HandleSkill2() { RequestSkill(1); }
	void HandleSkill3() { RequestSkill(2); }
	void RequestSkill(int32 SlotIndex);
	void HandleDeath(AActor* DeadActor);
	void HandleHealthChanged(float Current, float Max);
	bool ApplySkeletalAppearance(USkeletalMesh* SkeletalMesh, UClass* AnimClass);
	AActor* FindAimTarget() const;
	void ShowText(const FString& Message, const FLinearColor& Color) const;

	UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> SpringArm;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAHealthComponent> Health;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAStatsComponent> Stats;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAHitFlashComponent> HitFlash;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> VisualRoot;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USAWorldHealthBarComponent> HealthBar;

	UPROPERTY() TObjectPtr<UInputMappingContext> MappingContext;
	UPROPERTY() TObjectPtr<UInputAction> MoveAction;
	UPROPERTY() TObjectPtr<UInputAction> FireAction;
	UPROPERTY() TArray<TObjectPtr<UInputAction>> SkillActions;

	UPROPERTY() TObjectPtr<USADamageFormula> Formula;
	UPROPERTY() TScriptInterface<ISACombatantQuery> Combatants;
	UPROPERTY() TScriptInterface<ISABattleCommands> Commands;
	UPROPERTY() TScriptInterface<ISAFxService> Fx;
	UPROPERTY() TScriptInterface<ISAFloatingTextService> Text;

	float FireCooldown = 0.f;
	float CapsuleHalfHeight = 95.f;
	bool bCombatEnabled = false;
};

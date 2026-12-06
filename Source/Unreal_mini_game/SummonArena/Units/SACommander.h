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

struct FSACommanderSetup
{
	FSAStatBlock Stats;
	ESAElement Element = ESAElement::Light;
	const FSAAppearanceDefinition* Appearance = nullptr;
	USkeletalMesh* SkeletalMesh = nullptr;
	UClass* AnimClass = nullptr;
	USADamageFormula* Formula = nullptr;
	TScriptInterface<ISACombatantQuery> Combatants;
	TScriptInterface<ISABattleCommands> Commands;
	TScriptInterface<ISAFxService> Fx;
	TScriptInterface<ISAFloatingTextService> Text;
};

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

	virtual ESATeam GetTeam() const override { return ESATeam::Ally; }
	virtual bool IsAlive() const override;
	virtual float GetHealthPercent() const override;
	virtual FSADamageResult ReceiveDamage(const FSADamageRequest& Request) override;
	virtual float ReceiveHeal(float Amount) override;
	virtual float GetMaxHealth() const override;
	virtual void AddStatModifier(const FSAStatModifier& Modifier) override;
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

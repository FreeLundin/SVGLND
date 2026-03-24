// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Gameplay Abilities

#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "Abilities/GameplayAbility.h"
#include "AdventureGameplayAbility.generated.h"

UCLASS(Abstract)
class SVGLND__API USVGLND_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	USVGLND_GameplayAbility();

	/**
	 * Designer‑editable cooldown duration (seconds).
	 * Child ability blueprints can tweak this value per‑ability.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SVGLND_|Ability")
	float CooldownTime = 0.f;

	/** Called on any ability instance when it becomes active. */
	UFUNCTION(BlueprintImplementableEvent, Category = "SVGLND_|Ability")
	void BP_OnActivated();

	/** Called when the ability ends. bWasCancelled indicates whether it ended prematurely. */
	UFUNCTION(BlueprintImplementableEvent, Category = "SVGLND_|Ability")
	void BP_OnEnded(bool bWasCancelled);

protected:
	// override base activation/ending so we can forward to blueprint events
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData *TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility, bool bWasCancelled) override;
};

UCLASS()
class SVGLND__API UGA_SVGLND_Sprint : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_Sprint();
};

UCLASS()
class SVGLND__API UGA_SVGLND_Dodge : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_Dodge();
};

UCLASS()
class SVGLND__API UGA_SVGLND_Traversal : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_Traversal();

	// perform traversal logic when the ability activates
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData *TriggerEventData) override;
};

UCLASS()
class SVGLND__API UGA_SVGLND_Climb : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_Climb();

	// invoke climb traversal when activated
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData *TriggerEventData) override;
};

UCLASS()
class SVGLND__API UGA_SVGLND_Interact : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_Interact();
};

UCLASS()
class SVGLND__API UGA_SVGLND_LightAttack : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_LightAttack();

	// on activation we grant ritual energy
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData *TriggerEventData) override;
};

UCLASS()
class SVGLND__API UGA_SVGLND_HeavyAttack : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_HeavyAttack();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData *TriggerEventData) override;
};

// new defensive abilities added in Phase 2
UCLASS()
class SVGLND__API UGA_SVGLND_Block : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_Block();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData *TriggerEventData) override;
};

UCLASS()
class SVGLND__API UGA_SVGLND_Parry : public USVGLND_GameplayAbility
{
	GENERATED_BODY()

public:
	UGA_SVGLND_Parry();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo *ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData *TriggerEventData) override;
};
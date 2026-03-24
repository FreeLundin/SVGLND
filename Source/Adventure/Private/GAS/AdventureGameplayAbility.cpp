// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Gameplay Abilities

#include "GAS/AdventureGameplayAbility.h"
#include "GAS/AdventureGameplayTags.h"
#include "GAS/AdventureAttributeSet.h"
#include "Core/AdventurePlayerState.h"

// traversal logic needs access to our character types
#include "Character/CBP_AdventureCharacter.h"
#include "Character/CBP_AdventureCharacter_Mover.h"
#include "Components/CapsuleComponent.h"

USVGLND_GameplayAbility::USVGLND_GameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

void USVGLND_GameplayAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData *TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// notify player state about combat action (reset decay timer)
	if (ActorInfo && ActorInfo->OwnerActor.IsValid())
	{
		if (ASVGLND_PlayerState *PS = Cast<ASVGLND_PlayerState>(ActorInfo->OwnerActor.Get()))
		{
			PS->OnAbilityUsed();
		}
	}

	// forward to blueprint if implemented
	BP_OnActivated();
}

void USVGLND_GameplayAbility::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	// notify blueprint
	BP_OnEnded(bWasCancelled);
}

UGA_SVGLND_Sprint::UGA_SVGLND_Sprint()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Sprint);
	SetAssetTags(Tags);
}

UGA_SVGLND_Dodge::UGA_SVGLND_Dodge()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Dodge);
	SetAssetTags(Tags);
}

UGA_SVGLND_Traversal::UGA_SVGLND_Traversal()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Traversal);
	SetAssetTags(Tags);
}

UGA_SVGLND_Climb::UGA_SVGLND_Climb()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Climb);
	SetAssetTags(Tags);
}

UGA_SVGLND_Interact::UGA_SVGLND_Interact()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Interact);
	SetAssetTags(Tags);
}

UGA_SVGLND_LightAttack::UGA_SVGLND_LightAttack()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Attack_Light);
	SetAssetTags(Tags);
}

UGA_SVGLND_HeavyAttack::UGA_SVGLND_HeavyAttack()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Attack_Heavy);
	SetAssetTags(Tags);
}

UGA_SVGLND_Block::UGA_SVGLND_Block()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Attack_Block);
	SetAssetTags(Tags);
}

UGA_SVGLND_Parry::UGA_SVGLND_Parry()
{
	FGameplayTagContainer Tags;
	Tags.AddTag(SVGLND_GameplayTags::Ability_Attack_Parry);
	SetAssetTags(Tags);
}

void UGA_SVGLND_Traversal::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData *TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// when the ability fires we simply forward the request to the character
	if (ActorInfo && ActorInfo->AvatarActor.IsValid())
	{
		// try mover variant first (calls blueprint hooks)
		if (ACBP_SVGLND_Character_Mover *Mover = Cast<ACBP_SVGLND_Character_Mover>(ActorInfo->AvatarActor.Get()))
		{
			// blueprint side will decide vault/mantle/climb based on context
			Mover->RequestTraversalVault();
		}
		else if (ACBP_SVGLND_Character *Char = Cast<ACBP_SVGLND_Character>(ActorInfo->AvatarActor.Get()))
		{
			// fallback for legacy character: perform a simple query that uses forward vector
			FVector Direction = Char->GetLastMovementInputVector();
			if (Direction.IsNearlyZero())
			{
				Direction = Char->GetActorForwardVector();
			}
			FS_TraversalCheckInputs Inputs = Char->GetTraversalCheckInputs(Direction);
			bool bTraversalCheckFailed = true;
			bool bMontageSelectionFailed = true;
			FS_TraversalCheckResult Result;
			Char->TryTraversalAction(Inputs, false, bTraversalCheckFailed, bMontageSelectionFailed, Result,
									 Char->GetActorLocation(),
									 Char->GetCapsuleComponent()->GetScaledCapsuleRadius(),
									 Char->GetCapsuleComponent()->GetScaledCapsuleHalfHeight(),
									 FVector::ZeroVector, FVector::ZeroVector,
									 FHitResult(), 0, 0.0, TArray<UAnimMontage *>());
		}
	}

	// we don't need to stay active, ability is instant
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_SVGLND_Climb::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData *TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (ActorInfo && ActorInfo->AvatarActor.IsValid())
	{
		if (ACBP_SVGLND_Character_Mover *Mover = Cast<ACBP_SVGLND_Character_Mover>(ActorInfo->AvatarActor.Get()))
		{
			Mover->RequestTraversalClimb();
		}
		else if (ACBP_SVGLND_Character *Char = Cast<ACBP_SVGLND_Character>(ActorInfo->AvatarActor.Get()))
		{
			// legacy fallback is not available in this class; use specialized mover interface if needed
			// TODO: Map to character-specific traversal request when character supports it.
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_SVGLND_LightAttack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData *TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (ActorInfo && ActorInfo->AbilitySystemComponent.IsValid())
	{
		FGameplayAttribute Attr = USVGLND_AttributeSet::GetRitualEnergyAttribute();
		ActorInfo->AbilitySystemComponent->ApplyModToAttribute(Attr, EGameplayModOp::Additive, 3.0f);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_SVGLND_HeavyAttack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData *TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (ActorInfo && ActorInfo->AbilitySystemComponent.IsValid())
	{
		FGameplayAttribute Attr = USVGLND_AttributeSet::GetRitualEnergyAttribute();
		ActorInfo->AbilitySystemComponent->ApplyModToAttribute(Attr, EGameplayModOp::Additive, 8.0f);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_SVGLND_Block::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData *TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// block grants a small amount of ritual energy for successful defense
	if (ActorInfo && ActorInfo->AbilitySystemComponent.IsValid())
	{
		FGameplayAttribute Attr = USVGLND_AttributeSet::GetRitualEnergyAttribute();
		ActorInfo->AbilitySystemComponent->ApplyModToAttribute(Attr, EGameplayModOp::Additive, 1.0f);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_SVGLND_Parry::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo *ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData *TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// parry gives a moderate energy bonus on perfect timing
	if (ActorInfo && ActorInfo->AbilitySystemComponent.IsValid())
	{
		FGameplayAttribute Attr = USVGLND_AttributeSet::GetRitualEnergyAttribute();
		ActorInfo->AbilitySystemComponent->ApplyModToAttribute(Attr, EGameplayModOp::Additive, 5.0f);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

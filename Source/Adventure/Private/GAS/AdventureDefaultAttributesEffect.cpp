// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Default Attributes Gameplay Effect

#include "GAS/AdventureDefaultAttributesEffect.h"
#include "GAS/AdventureAttributeSet.h"

UGE_SVGLND_DefaultAttributes::UGE_SVGLND_DefaultAttributes()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FGameplayModifierInfo HealthMod;
	HealthMod.Attribute = USVGLND_AttributeSet::GetHealthAttribute();
	HealthMod.ModifierOp = EGameplayModOp::Override;
	HealthMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(HealthMod);

	FGameplayModifierInfo MaxHealthMod;
	MaxHealthMod.Attribute = USVGLND_AttributeSet::GetMaxHealthAttribute();
	MaxHealthMod.ModifierOp = EGameplayModOp::Override;
	MaxHealthMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(MaxHealthMod);

	FGameplayModifierInfo StaminaMod;
	StaminaMod.Attribute = USVGLND_AttributeSet::GetStaminaAttribute();
	StaminaMod.ModifierOp = EGameplayModOp::Override;
	StaminaMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(StaminaMod);

	FGameplayModifierInfo MaxStaminaMod;
	MaxStaminaMod.Attribute = USVGLND_AttributeSet::GetMaxStaminaAttribute();
	MaxStaminaMod.ModifierOp = EGameplayModOp::Override;
	MaxStaminaMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(MaxStaminaMod);

	FGameplayModifierInfo RitualEnergyMod;
	RitualEnergyMod.Attribute = USVGLND_AttributeSet::GetRitualEnergyAttribute();
	RitualEnergyMod.ModifierOp = EGameplayModOp::Override;
	RitualEnergyMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(RitualEnergyMod);

	FGameplayModifierInfo MaxRitualEnergyMod;
	MaxRitualEnergyMod.Attribute = USVGLND_AttributeSet::GetMaxRitualEnergyAttribute();
	MaxRitualEnergyMod.ModifierOp = EGameplayModOp::Override;
	MaxRitualEnergyMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(MaxRitualEnergyMod);
}

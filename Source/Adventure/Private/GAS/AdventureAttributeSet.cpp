// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Attribute Set

#include "GAS/AdventureAttributeSet.h"
#include "Net/UnrealNetwork.h"

USVGLND_AttributeSet::USVGLND_AttributeSet()
{
	Health = 100.0f;
	MaxHealth = 100.0f;
	Stamina = 100.0f;
	MaxStamina = 100.0f;
	RitualEnergy = 100.0f;
	MaxRitualEnergy = 100.0f;
	// new mechanics
	Rage = 0.0f;
	MaxRage = 100.0f;
	Shield = 0.0f;
	MaxShield = 100.0f;
}

void USVGLND_AttributeSet::OnRep_Health(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, Health, OldValue);
}

void USVGLND_AttributeSet::OnRep_MaxHealth(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, MaxHealth, OldValue);
}

void USVGLND_AttributeSet::OnRep_Stamina(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, Stamina, OldValue);
}

void USVGLND_AttributeSet::OnRep_MaxStamina(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, MaxStamina, OldValue);
}

void USVGLND_AttributeSet::OnRep_RitualEnergy(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, RitualEnergy, OldValue);
}

void USVGLND_AttributeSet::OnRep_MaxRitualEnergy(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, MaxRitualEnergy, OldValue);
}

void USVGLND_AttributeSet::OnRep_Rage(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, Rage, OldValue);
}

void USVGLND_AttributeSet::OnRep_MaxRage(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, MaxRage, OldValue);
}

void USVGLND_AttributeSet::OnRep_Shield(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, Shield, OldValue);
}

void USVGLND_AttributeSet::OnRep_MaxShield(const FGameplayAttributeData &OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USVGLND_AttributeSet, MaxShield, OldValue);
}

void USVGLND_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, MaxStamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, RitualEnergy, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, MaxRitualEnergy, COND_None, REPNOTIFY_Always);
	// new attributes
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, Rage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, MaxRage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, Shield, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USVGLND_AttributeSet, MaxShield, COND_None, REPNOTIFY_Always);
}

// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Attribute Set

#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "AdventureAttributeSet.generated.h"

#define SVGLND__ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName)               \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName)               \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class SVGLND__API USVGLND_AttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	USVGLND_AttributeSet();

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Attributes")
	FGameplayAttributeData Health;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Attributes")
	FGameplayAttributeData MaxHealth;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, MaxHealth)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Stamina, Category = "Attributes")
	FGameplayAttributeData Stamina;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, Stamina)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxStamina, Category = "Attributes")
	FGameplayAttributeData MaxStamina;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, MaxStamina)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_RitualEnergy, Category = "Attributes")
	FGameplayAttributeData RitualEnergy;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, RitualEnergy)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxRitualEnergy, Category = "Attributes")
	FGameplayAttributeData MaxRitualEnergy;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, MaxRitualEnergy)

	// Extra mechanics for BZRKR-style gameplay
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Rage, Category = "Attributes")
	FGameplayAttributeData Rage;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, Rage)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxRage, Category = "Attributes")
	FGameplayAttributeData MaxRage;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, MaxRage)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Shield, Category = "Attributes")
	FGameplayAttributeData Shield;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, Shield)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxShield, Category = "Attributes")
	FGameplayAttributeData MaxShield;
	SVGLND__ATTRIBUTE_ACCESSORS(USVGLND_AttributeSet, MaxShield)

	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_Stamina(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_MaxStamina(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_RitualEnergy(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_MaxRitualEnergy(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_Rage(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_MaxRage(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_Shield(const FGameplayAttributeData &OldValue) const;

	UFUNCTION()
	void OnRep_MaxShield(const FGameplayAttributeData &OldValue) const;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &OutLifetimeProps) const override;
};

#undef SVGLND__ATTRIBUTE_ACCESSORS

#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "Abilities/GameplayAbility.h"
#include "AdventureBaseAbility.generated.h"

UCLASS()
class SVGLND__API USVGLND_BaseAbility : public UGameplayAbility
{
    GENERATED_BODY()

public:
    // Constructor
    USVGLND_BaseAbility();

    // Ritual cost for this ability
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
    float RitualCost = 0.0f;

    // Optional blueprint-callable activation hook
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ability")
    void OnActivate();
    virtual void OnActivate_Implementation();
};